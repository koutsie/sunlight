#include <pspkernel.h>
#include <pspsysmem_kernel.h>
#include <pspdisplay_kernel.h>
#include <pspiofilemgr.h>
#include <psppower.h>
#include <string.h>
#include "sysconhk.h"

PSP_MODULE_INFO("sunlight", 0x1000, 1, 1);

static int levels[5];
static int lvl_cnt;

static const int def_1k[] = {40, 55, 70, 85};
static const int def_2k[] = {40, 55, 70, 85, 100};
static const int def_3k[] = {48, 64, 80, 92, 100};

static int parse_int(const char **p)
{
	int v = 0;
	while (**p >= '0' && **p <= '9')
		v = v * 10 + (*(*p)++ - '0');
	return v;
}

static void parse_ini(int model)
{
	char buf[256];

	SceUID fd = sceIoOpen("ef0:/seplugins/sunlight.ini", PSP_O_RDONLY, 0777);
	if (fd < 0)
		fd = sceIoOpen("ms0:/seplugins/sunlight.ini", PSP_O_RDONLY, 0777);
	if (fd < 0)
		return;

	int sz = sceIoRead(fd, buf, sizeof(buf) - 1);
	sceIoClose(fd);
	if (sz <= 0)
		return;
	buf[sz] = 0;

	char sec[4];
	sec[0] = '[';
	sec[1] = '0' + model;
	sec[2] = ']';
	sec[3] = 0;

	const char *p = strstr(buf, sec);
	if (!p)
		return;
	p = strstr(p, "levels=");
	if (!p)
		return;
	p += 7;

	int i = 0;
	while (*p && *p != '\n' && *p != '\r' && i < 5) {
		while (*p == ' ' || *p == ',')
			p++;
		if (*p >= '0' && *p <= '9')
			levels[i++] = parse_int(&p);
		else
			p++;
	}
	if (i > 0)
		lvl_cnt = i;
}

static void write_default_ini(void)
{
	const char txt[] =
	    "[0]\nlevels=40,55,70,85\n"
	    "[1]\nlevels=40,55,70,85,100\n"
	    "[2]\nlevels=48,64,80,92,100\n"
	    "[4]\nlevels=48,64,80,92,100\n";

	SceUID fd = sceIoOpen("ef0:/seplugins/sunlight.ini", PSP_O_RDONLY, 0777);
	if (fd >= 0) {
		sceIoClose(fd);
		return;
	}
	fd = sceIoOpen("ms0:/seplugins/sunlight.ini", PSP_O_RDONLY, 0777);
	if (fd >= 0) {
		sceIoClose(fd);
		return;
	}

	sceIoMkdir("ef0:/seplugins", 0777);
	sceIoMkdir("ms0:/seplugins", 0777);

	fd = sceIoOpen("ef0:/seplugins/sunlight.ini", PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777);
	if (fd < 0)
		fd = sceIoOpen("ms0:/seplugins/sunlight.ini", PSP_O_WRONLY | PSP_O_CREAT | PSP_O_TRUNC, 0777);
	if (fd >= 0) {
		sceIoWrite(fd, txt, sizeof(txt) - 1);
		sceIoClose(fd);
	}
}

static int find_level(int brightness)
{
	for (int i = lvl_cnt - 1; i > 0; i--)
		if (brightness >= (levels[i] + levels[i - 1]) / 2)
			return i;
	return 0;
}

void syscon_ctrl(sceSysconPacket *pkt)
{
	static int prev_lcd;

	if (pkt->rx_response != 0x07)
		return;

	u32 btns = ~syscon_get_dword(pkt->rx_data);
	int lcd = (btns & SYSCON_CTRL_LCD) != 0;

	if (lcd && !prev_lcd) {
		int b, cur;
		sceDisplayGetBrightness(&b, 0);
		cur = find_level(b);
		cur = (cur + 1) % lvl_cnt;
		sceDisplaySetBrightness(levels[cur], 0);
	}
	prev_lcd = lcd;

	if (lcd) {
		btns &= ~SYSCON_CTRL_LCD;
		syscon_put_dword(pkt->rx_data, ~btns);
		syscon_make_checksum(&pkt->rx_sts);
		scePowerTick(PSP_POWER_TICK_DISPLAY);
	}
}

int module_start(SceSize args, void *argp)
{
	(void)args;
	(void)argp;

	int model = sceKernelGetModel();

	if (model == 0) {
		memcpy(levels, def_1k, sizeof(def_1k));
		lvl_cnt = 4;
	} else if (model == 1) {
		memcpy(levels, def_2k, sizeof(def_2k));
		lvl_cnt = 5;
	} else {
		memcpy(levels, def_3k, sizeof(def_3k));
		lvl_cnt = 5;
	}

	parse_ini(model);
	write_default_ini();

	install_syscon_hook();
	return 0;
}

int module_stop(void)
{
	uninstall_syscon_hook();
	return 0;
}

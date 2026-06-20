#ifndef SYSCON_H
#define SYSCON_H

#include <pspkerneltypes.h>

#define SYSCON_CTRL_LCD 0x00040000

typedef struct sceSysconPacket {
	u8 unk00[4];
	u8 unk04[2];
	u8 status;
	u8 unk07;
	u8 unk08[4];
	u8 tx_cmd;
	u8 tx_len;
	u8 tx_data[14];
	u8 rx_sts;
	u8 rx_len;
	u8 rx_response;
	u8 rx_data[9];
	u32 unk28;
	void (*callback)(struct sceSysconPacket *, u32);
	u32 callback_r28;
	u32 callback_arg2;
	u8 unk38[0x0d];
	u8 old_sts;
	u8 cur_sts;
	u8 unk47[0x21];
} sceSysconPacket;

typedef struct sceSysconDebugHandlers {
	void (*handler1)(sceSysconPacket *packet);
	void (*before_tx)(sceSysconPacket *packet);
	void (*after_rx)(sceSysconPacket *packet);
	void (*handler4)(sceSysconPacket *packet);
} sceSysconDebugHandlers;

void sceSysconSetDebugHandlers(sceSysconDebugHandlers *handlers);
void syscon_ctrl(sceSysconPacket *packet);
void syscon_make_checksum(void *data);
void syscon_put_dword(u8 *ptr, u32 value);
u32 syscon_get_dword(u8 *ptr);
void install_syscon_hook(void);
void uninstall_syscon_hook(void);

#endif

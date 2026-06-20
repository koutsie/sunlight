<img src="assets/sunlight.webp" style="width: 128px; height: 128px;" alt="sunlight plugin logo">

# sunlight

yet another brighntess plugin.
yes, just like holdplus.

## config format

kachow, the config from `seplugins/sunlight.ini` on either `ef0:` or `ms0:` is read as such:

```ini
[0]
levels=40,55,70,85

[1]
levels=40,55,70,85,100

[2]
levels=48,64,80,92,100

[4]
levels=48,64,80,92,100
```

### models

| number  | psp model        |
|---------|------------------|
| `[0]`   | psp-1000 (fat)   |
| `[1]`   | psp-2000 (slim)  |
| `[2]`   | psp-3000 (brite) |
| `[4]`   | psp go           |

### brightness levels

`levels=` is followed by 3 to 5 comma-separated integers, each a brightness value (0-100). you can use fewer levels than the defaults if you'd like.


## installation

copy `sunlight.prx` to `ms0:/seplugins/` (or `ef0:/seplugins/`)
use ARK's custom launcher to install to *always*.


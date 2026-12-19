# ps2-bios-screensaver
A 3D animation built in C with [raylib](https://www.raylib.com/), inspired by the ps2 bios clock

## Requirements
- `gcc` (or `clang`)
- `raylib`

## How to run (linux)
```bash
gcc main.c -o ps2_clock -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 && ./ps2_clock ; rm ps2_clock
```

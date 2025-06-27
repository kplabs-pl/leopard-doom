# Leopard DOOM

## Building
1. Download Leopard SDK
2. Install Leopard SDK
3. In `<sdk_dir>/environment-setup-cortexa72-cortexa53-xilinx-linux` change line with `CFLAGS` to switch optimization to `-Os` and remove `-g` flag
4. `. /opt/leopard/2021.2/environment-setup-cortexa72-cortexa53-xilinx-linux`
5. in `<src/doomgeneric>` run `make -f Makefile.leopard`

## Outputs

- executable - `<src>/doomgeneric/doomgeneric`
- WAD - `wad/doom1.wad`
- demo - `demos/demo.lmp`

## Running DOOM

```
doomgeneric -playdemo <demo_path> -statdump <stat_path> -runid <id> [-quality <quality>] [-ticks <ticks>] [-iwad <wad_path>] 
```

- `<demo_path>` - path to `*.lmp` demo file
- `<stat_path>` - path to stats output file
- `<id>` - doomgeneric will create directory `frames/<id>` with output frames.
- `<quality>` - optional JPG quality. Default: 95
- `<ticks>` - optional time ticks between frames. Lower value == more FPS. Default: 5 (its more or less 25 FPS)
- `<wad_path>` - path to WAD file. if WAD file is in the same directory as executable this argument may be ommited.

# The Wild Thornberrys: Animal Adventures decompilation

A matching decompilation of *The Wild Thornberrys: Animal Adventures* for the original PlayStation
(USA, SLUS-01128). The C code here, built with the right compiler, turns into exactly the same
bytes as the code on the disc.

This is an unofficial fan project, made to preserve the game and learn how it works. It is not
affiliated with or endorsed by the game's developers, publisher or rights holders, or by Sony. All
rights to the game stay with their owners.

**You need your own copy of the game.** No game files are included, and the compiler isn't either.
Please don't ask for them.

## Status

Every C function in the finished game matches.

| | |
|---|---|
| C functions matched | 1,140 (337,824 bytes) |
| Handwritten assembly and startup code | 4,840 bytes, made from your disc |
| Rebuilt files identical to the disc | the main program and all 15 level and menu files |

Matching doesn't mean everything is understood. Names like `func_80015758`, `D_8008DA5C` and
`unk62` mark things that don't have a real name yet.

## What isn't included

- The game's program, level files, graphics, sound, music, video or any other disc content.
- The game's handwritten assembly. A script makes it from your disc.
- Sony's libraries, the compiler's libraries and the game's data. The rebuild copies these from
  your disc, so this isn't a standalone source release or a PC port.
- The compiler.

## Building

This has only been tested on Windows, with Git Bash. You need:

- **Python 3**, available as `python`. No extra packages.
- **A shell** that runs `sh` scripts, such as Git Bash.
- **CodeWarrior for PlayStation Release 5**, for its compiler file, `cc_mips.dll`. Release 4 does
  not match. The SHA-256 of the right file is
  `d5451a45ab2ed27fdf5832ea641071b62f25157e3ff84e551f9202b4165d7bf8`.
- **mwccwrap**, an open source tool that runs that compiler from the command line. Its build makes
  `mwccwrap.exe`, `PluginLib3.dll` and `ASINTPPC.DLL`.
- **These files from your own USA disc**, laid out as they are on the disc:

```
disc/
  SLUS_011.28
  GAME.BAF
  BIN/
```

Put `cc_mips.dll` and the three mwccwrap files together in one folder. Then, in this folder:

```sh
export TOOLS="C:/path/to/compiler/folder"
export EXE="C:/path/to/disc/SLUS_011.28"
export BIN="C:/path/to/disc/BIN"

python tools/extract_asm.py "$EXE"    # once, makes the assembly from your disc
sh build.sh
```

Each function that matches prints `MATCH`. A complete build ends with:

```
16 files rebuilt, all identical to the original: 337824 bytes from C, 4840 from assembly (98.6% C)
```

The results are in `build/`. Both `asm/` and `build/` hold the game's own code, so don't share or
commit them. Git already ignores them.

The order of the files in `build.sh` matters: the compiler carries some state from one file to the
next, and a few functions only match in this order.

## What's where

| | |
|---|---|
| `src/` | The main program |
| `src/<level>/` | The code of one level, or of the menus, with its own `symbols.txt` |
| `symbols.txt` | Names and their addresses in the game |
| `tools/compare.py` | Compares each compiled function with your disc |
| `tools/rebuild.py` | Puts the whole program back together and checks it |
| `tools/extract_asm.py` | Makes the assembly from your disc |
| `tools/mips.py` | A small disassembler, used by `extract_asm.py` |

The level folders use the game's own short names:

| | | | |
|---|---|---|---|
| `bamboo` | Bamboo Baffle | `night` | The Nightwalkers |
| `capybara` | Grin and Capybara It | `nile` | After the Nile Crocodile |
| `cover` | Cover Your Tracks | `raven` | Raven Lunatics |
| `geyser` | Geyser golf | `savannah` | Savannah Snarl |
| `gull` | Don't Be Gull-able | `sphx` | Sphinx Jinx |
| `menu` | Title menu, country maps and Comvee | `stalac` | In a Stalactite Spot |
| `mtails` | Monkey Tales | `vine` | Another Vine Mess |
| | | `wthings` | Wild Things |

## Where the names come from

Many function, variable and file names are the developers' own. They come from a linker map, a list
of names and addresses that the developers' build tools wrote for an earlier build. They are kept
because they are part of the game's history. The map isn't included. The other names, and the
comments, were written for this project and may be wrong.

For the people who made the game, see its own credits.

## License

No license is given. The game's code belongs to its rights holders, and this project can't license
it to anyone.

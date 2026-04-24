*This project has been created as part of the 42 curriculum by yyuskiv.*

---

# so_long

A small 2D top-down game built in C using the MiniLibX graphics library, created as part of the 42 school curriculum.

---

## Description

**so_long** is a tile-based 2D game in which the player navigates a map, collects all items, and reaches the exit. The project focuses on event-driven programming, 2D rendering with sprites, map parsing and validation, and pathfinding.

**Goal:** collect every collectible (`C`) on the map and then step onto the exit (`E`) — without getting stuck.

**Overview of what the project covers:**

- Parsing and strict validation of `.ber` map files
- Map integrity checks: rectangular shape, wall borders, valid characters, unique player and exit
- Pathfinding via BFS (Breadth-First Search) to verify that all collectibles and the exit are reachable from the player's starting position — including a second BFS pass that blocks the exit, to catch cases where a collectible is only reachable by passing through the exit
- 2D rendering using XPM sprite images via MiniLibX
- Keyboard input handling with directional sprites (up / down / left / right)
- Move counter printed to the shell on every step
- Clean memory management and graceful exit on ESC or window close

**Map format (`.ber`):**

| Character | Meaning |
|---|---|
| `1` | Wall |
| `0` | Empty space |
| `P` | Player starting position (exactly 1) |
| `C` | Collectible (at least 1) |
| `E` | Exit (exactly 1) |

---

## Instructions

### Requirements

- Linux (X11 display server)
- `cc` / `clang`
- MiniLibX (included as `minilibx-linux/`)
- libft (included as `libft/`)

### Installation

```bash
# Clone the repository
git clone <your-repo-url> so_long
cd so_long

# Extract MiniLibX if not already unpacked
tar -xzf minilibx-linux.tgz

# Compile
make
```

### Running

```bash
./so_long maps/map.ber
```

### Controls

| Key | Action |
|---|---|
| `W` / `↑` | Move up |
| `S` / `↓` | Move down |
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `ESC` | Quit the game |

### Makefile rules

```bash
make        # compile
make clean  # remove object files
make fclean # remove object files and binary
make re     # fclean + compile
```

### Map rules

- Must have `.ber` extension
- Must be rectangular and fully surrounded by walls (`1`)
- Must contain exactly one `P`, one `E`, and at least one `C`
- All collectibles and the exit must be reachable from `P`
- No collectible may be reachable only by passing through the exit

### Example valid map

```
111111111
1P0000001
101111101
101000E01
10100C001
100000001
111111111
```

---

## Project Structure

```
so_long/
├── main.c                  — entry point, argument checks, game launch
├── map.c                   — window size calculation, tile rendering
├── read_map.c              — .ber file reading line by line
├── validate_input.c        — map content and border validation
├── check_valid_path.c      — BFS setup, grid copy, path verification
├── check_path_exit.c       — second BFS: collectibles reachable without exit
├── bfs.c                   — BFS algorithm implementation
├── move.c                  — player movement, collectible pickup logic
├── key_hook.c              — keyboard events, memory cleanup
├── place_images.c          — MiniLibX image rendering
├── initializer.c           — texture loading
├── victory.c               — win screen output
├── error.c                 — error handling, clean exit
├── helpers.c               — find player position, grid free, calloc failure
├── so_long.h               — structs, defines, prototypes
├── libft/                  — custom C library (ft_printf, GNL, utils)
├── minilibx-linux/         — MiniLibX graphics library
├── maps/                   — .ber map files
└── textures/               — .xpm sprite files
```

---

## Resources

### Documentation

- [42 MiniLibX Linux](https://github.com/42Paris/minilibx-linux) — source repository for the Linux version of MiniLibX

### Articles & Tutorials

https://medium.com/@digitalpoolng/42-so-long-and-thanks-for-all-the-fish-building-your-first-2d-game-in-c-ccd24034bc8b

### AI Usage

Claude (Anthropic) was used during development of this project for the following:

- **Test script** — generating a comprehensive bash test suite covering argument errors, invalid characters, border checks, path validation, and valid map cases
- Stracturing this README.md
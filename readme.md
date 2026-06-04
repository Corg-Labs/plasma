# Plasma

Old-school demoscene plasma effect with ANSI color, in C.

A small, self-contained demo written in **pure C** — no external libraries,
just the standard library and POSIX. Part of the [Corg-Labs](https://github.com/Corg-Labs)
collection of single-file C programs.

---

## How It Works

1. A sum of sine waves is evaluated per cell each frame
2. A radial sine adds the classic rolling-blob look
3. The value is mapped into the 216-color ANSI cube
4. Animating the time term scrolls the whole field

---

# Tutorial

This tutorial walks through every stage of the plasma effect — from terminal
setup to color mapping — using the actual code in `plasma.c`.

## 1. Terminal Setup and Signal Handling

Before drawing anything, the program configures the terminal and registers a
clean-exit handler so **Ctrl-C** restores the cursor instead of leaving the
screen dirty.

```c
static volatile int running = 1;
static void stop(int s){ (void)s; running = 0; }

int main(void){
    signal(SIGINT, stop);
    printf("\033[2J\033[?25l");   /* clear screen, hide cursor */
```

`\033[2J` erases the display; `\033[?25l` hides the cursor so it does not
flicker during animation. When `running` drops to 0 the main loop exits and the
cleanup sequence (`\033[0m\033[?25h\033[2J\033[H`) resets colours, shows the
cursor, and clears the screen.

## 2. The Grid Dimensions

The canvas is fixed at compile time with two `#define` constants:

```c
#define W 80
#define H 40
```

Every frame, a nested loop iterates over all `W × H = 3200` cells. Keeping the
dimensions as named constants makes it trivial to resize the effect for a
different terminal without touching the math.

## 3. The Four-Sine Plasma Formula

The heart of the effect is a scalar value `v` computed for each cell `(x, y)`
at time `t`:

```c
double v = sin(x*0.2 + t)
         + sin(y*0.3 + t*1.3)
         + sin((x+y)*0.15 + t*0.7)
         + sin(sqrt((double)((x-W/2)*(x-W/2)+(y-H/2)*(y-H/2)))*0.3 - t);
```

Each term contributes a different visual layer:

| Term | Pattern | Animation speed |
|------|---------|-----------------|
| `sin(x*0.2 + t)` | Vertical stripes | 1× |
| `sin(y*0.3 + t*1.3)` | Horizontal stripes | 1.3× |
| `sin((x+y)*0.15 + t*0.7)` | Diagonal ripple | 0.7× |
| `sin(sqrt(…)*0.3 - t)` | Radial blob from centre | 1× (inward) |

Adding four sine waves with incommensurable frequencies produces the
never-repeating, organically shifting colour field that is the signature
look of demoscene plasma.

## 4. Mapping the Value to an ANSI 256-Color Index

`v` is the sum of four `sin` calls, so it ranges from −4 to +4. The next line
rescales that interval onto the 216-color 6×6×6 cube (indices 16–231) of the
xterm 256-color palette:

```c
int c = (int)((v + 4) / 8 * 215) + 16;  /* 16..231 color cube */
```

Step by step:

- `v + 4` shifts the range from `[-4, 4]` to `[0, 8]`
- `/ 8` normalises to `[0, 1]`
- `* 215` scales to `[0, 215]` (the 216 cube has 215 steps between first and last)
- `+ 16` offsets to the cube's base index

The result is always an integer in `[16, 231]`, covering the full color cube
without touching the 16 basic colors (0–15) or the greyscale ramp (232–255).

## 5. Rendering a Cell with ANSI Background Color

Each cell is rendered as a single space character with its background color set
via the `48;5;n` SGR sequence:

```c
printf("\033[48;5;%dm ", c);
```

`\033[48;5;<n>m` selects xterm color `n` as the background; the trailing space
is the visible "pixel". After every row the color is reset so leftover
attributes do not bleed into the next line:

```c
printf("\033[0m\n");
```

## 6. The Animation Loop

After rendering one complete frame the program advances `t` and sleeps for one
tick:

```c
fflush(stdout);
t += 0.15;
usleep(50000);   /* ~20 fps */
```

`\033[H` (emitted at the top of each loop iteration) moves the cursor back to
the home position so the next frame overwrites the previous one in place —
no screen clear needed, no flicker. Incrementing `t` by `0.15` each tick at
50 ms per frame produces smooth, continuous motion at roughly 20 frames per
second.

---

## Build

```
gcc plasma.c -o plasma -lm
```

## Run

```
./plasma
```

## Controls

Press **Ctrl-C** to quit.

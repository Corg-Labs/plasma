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

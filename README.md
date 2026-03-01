# Mandelbrot Fractal Renderer (C / WebAssembly)

An interactive Mandelbrot set explorer that runs heavy number-crunching in C compiled to WebAssembly (WASM), with JavaScript handling the UI.

## How It Works

For each pixel on an 800x600 canvas, the C code maps it to a complex number `c` and iterates `z = z² + c` starting from `z = 0`. If `z` escapes (magnitude > 2) before hitting the iteration limit (called `maxIter`) (ie. gets too large), the pixel is colored based on how quickly it escaped using smooth HSV coloring. Points that never escape are colored black — these are "in" the Mandelbrot set.

The C code allocates a pixel buffer (`width * height * 4` bytes, RGBA) and writes directly into it. JavaScript reads this buffer from WASM's linear memory via `Module.HEAPU8` and paints it onto a `<canvas>` — no data copying needed.

Coordinates are passed from JS to C as fixed-point integers (multiplied by 1,000,000) to avoid issues with passing doubles through the WASM FFI.

## Project Structure

```
src/mandelbrot.c   - C renderer (render, get_buffer, free_buffer)
mandelbrot.html    - Interactive UI with canvas and controls
Makefile           - Build with emcc
build/             - Compiled output (mandelbrot.js, mandelbrot.wasm, mandelbrot.html)
```

## Prerequisites

- [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html) (emcc on PATH)

## Build

```bash
make
```

## Run

```bash
npx http-server build/
```

Open `http://localhost:8080/mandelbrot.html`.

## Controls

- **Click** on the fractal to recenter and zoom in (2x)
- **Zoom In / Zoom Out** — 2x zoom buttons
- **Reset** — return to the default view
- **Random** — jump to a random interesting location in the set
- **Iterations slider** (50–2000) — higher values reveal more detail at the fractal boundary but take longer to render

Render time is displayed at the bottom of the page.

## C Programming Concepts
* Pointers and manual memory allocation (malloc)
  * C allocates a pixel buffer with malloc(width * height * 4) — 4 bytes per pixel (R, G, B, A)
  * get_buffer() function returns the pointer to this buffer
  * shared linear memory between C and JS. Buffer is read directly by JS from WASM memory using Module.HEAPU8 
* Nested for loops
* Floating-point math (double)
* Bitwise/byte-level operations for RGBA color packing
* The math.h library (sqrt, log, sin, cos)
* Memory sharing pattern

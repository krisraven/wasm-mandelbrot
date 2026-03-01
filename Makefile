SHELL := /bin/bash
EMSDK_ENV := source emsdk/emsdk_env.sh 2>/dev/null &&

all: mandelbrot

mandelbrot:
	mkdir -p build
	$(EMSDK_ENV) emcc src/mandelbrot.c -O2 \
	  -s EXPORTED_FUNCTIONS='["_render","_get_buffer","_free_buffer"]' \
	  -s EXPORTED_RUNTIME_METHODS='["HEAPU8"]' \
	  -s ALLOW_MEMORY_GROWTH=1 \
	  -o build/mandelbrot.js
	cp mandelbrot.html build/

clean:
	rm -rf build/

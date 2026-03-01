#include <emscripten.h>
#include <stdlib.h>
#include <math.h>

static unsigned char *buffer = NULL;
static int buf_size = 0;

EMSCRIPTEN_KEEPALIVE
unsigned char *get_buffer(void) {
    return buffer;
}

EMSCRIPTEN_KEEPALIVE
void free_buffer(void) {
    free(buffer);
    buffer = NULL;
    buf_size = 0;
}

static void hsv_to_rgb(double h, double s, double v,
                       unsigned char *r, unsigned char *g, unsigned char *b) {
    double c = v * s;
    double x = c * (1.0 - fabs(fmod(h / 60.0, 2.0) - 1.0));
    double m = v - c;
    double r1, g1, b1;

    if (h < 60)       { r1 = c; g1 = x; b1 = 0; }
    else if (h < 120) { r1 = x; g1 = c; b1 = 0; }
    else if (h < 180) { r1 = 0; g1 = c; b1 = x; }
    else if (h < 240) { r1 = 0; g1 = x; b1 = c; }
    else if (h < 300) { r1 = x; g1 = 0; b1 = c; }
    else              { r1 = c; g1 = 0; b1 = x; }

    *r = (unsigned char)((r1 + m) * 255.0);
    *g = (unsigned char)((g1 + m) * 255.0);
    *b = (unsigned char)((b1 + m) * 255.0);
}

/* Parameters use fixed-point: centerX/centerY/zoom are multiplied by 1000000 */
EMSCRIPTEN_KEEPALIVE
void render(int width, int height,
            int centerX_fp, int centerY_fp, int zoom_fp,
            int maxIter) {
    double centerX = centerX_fp / 1000000.0;
    double centerY = centerY_fp / 1000000.0;
    double zoom = zoom_fp / 1000000.0;

    int needed = width * height * 4;
    if (buffer == NULL || buf_size < needed) {
        free(buffer);
        buffer = (unsigned char *)malloc(needed);
        buf_size = needed;
    }

    for (int py = 0; py < height; py++) {
        for (int px = 0; px < width; px++) {
            /* Map pixel to complex plane */
            double x0 = centerX + (px - width / 2.0) / (0.25 * zoom * width);
            double y0 = centerY + (py - height / 2.0) / (0.25 * zoom * height);

            double x = 0.0, y = 0.0;
            int iter = 0;

            /* Mandelbrot iteration: z = z^2 + c */
            while (x * x + y * y <= 4.0 && iter < maxIter) {
                double xtemp = x * x - y * y + x0;
                y = 2.0 * x * y + y0;
                x = xtemp;
                iter++;
            }

            int offset = (py * width + px) * 4;

            if (iter == maxIter) {
                /* Point is in the Mandelbrot set — black */
                buffer[offset]     = 0;
                buffer[offset + 1] = 0;
                buffer[offset + 2] = 0;
                buffer[offset + 3] = 255;
            } else {
                /* Smooth coloring using escape-time with log smoothing */
                double smooth_iter = iter + 1.0 - log(log(sqrt(x * x + y * y))) / log(2.0);
                double hue = fmod(smooth_iter * 7.0, 360.0);
                if (hue < 0) hue += 360.0;

                unsigned char r, g, b;
                hsv_to_rgb(hue, 0.9, 1.0, &r, &g, &b);

                buffer[offset]     = r;
                buffer[offset + 1] = g;
                buffer[offset + 2] = b;
                buffer[offset + 3] = 255;
            }
        }
    }
}

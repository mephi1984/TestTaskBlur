#include "blur.h"

#include "image.h"

void apply_blur(Image& src, Image& dst, float sigma) {
    int radius = ceil(sigma * 3);
    int size = radius * 2 + 1;
    std::vector<float> kernel(size);
    float sum = 0.0f;

    for (int i = -radius; i <= radius; i++) {
        kernel[i + radius] = exp(-(i * i) / (2 * sigma * sigma));
        sum += kernel[i + radius];
    }
    for (float& val : kernel) val /= sum;

    std::vector<std::vector<float>> temp_r(src.height, std::vector<float>(src.width));
    std::vector<std::vector<float>> temp_g(src.height, std::vector<float>(src.width));
    std::vector<std::vector<float>> temp_b(src.height, std::vector<float>(src.width));

    for (int y = 0; y < src.height; y++) {
        for (int x = 0; x < src.width; x++) {
            float r = 0, g = 0, b = 0;
            for (int i = -radius; i <= radius; i++) {
                int nx = std::min(std::max(x + i, 0), src.width - 1);
                r += src.row_pointers[y][nx * 4 + 0] * kernel[i + radius];
                g += src.row_pointers[y][nx * 4 + 1] * kernel[i + radius];
                b += src.row_pointers[y][nx * 4 + 2] * kernel[i + radius];
            }
            temp_r[y][x] = r; temp_g[y][x] = g; temp_b[y][x] = b;
        }
    }

    dst.width = src.width;
    dst.height = src.height;
    dst.row_pointers = (png_bytep*)malloc(sizeof(png_bytep) * dst.height);
    for (int y = 0; y < dst.height; y++) {
        dst.row_pointers[y] = (png_byte*)malloc(src.width * 4);
        for (int x = 0; x < dst.width; x++) {
            float r = 0, g = 0, b = 0;
            for (int i = -radius; i <= radius; i++) {
                int ny = std::min(std::max(y + i, 0), src.height - 1);
                r += temp_r[ny][x] * kernel[i + radius];
                g += temp_g[ny][x] * kernel[i + radius];
                b += temp_b[ny][x] * kernel[i + radius];
            }
            dst.row_pointers[y][x * 4 + 0] = (png_byte)r;
            dst.row_pointers[y][x * 4 + 1] = (png_byte)g;
            dst.row_pointers[y][x * 4 + 2] = (png_byte)b;
            dst.row_pointers[y][x * 4 + 3] = 255; // Alpha
        }
    }
}




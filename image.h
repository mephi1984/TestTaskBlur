#include <png.h>

struct Image {
    int width, height;
    png_bytep* row_pointers;
};

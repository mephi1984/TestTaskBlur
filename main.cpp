#include "blur.h"

#if 1
void apply_blur(Image& src, Image& dst, float sigma) {

	//TODO: make better version
}
#endif

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input.png>" << std::endl;
        return 1;
    }

    Image src, dst;
    read_png(argv[1], src);
    apply_blur(src, dst, 5.0f); // sigma = 5.0
    write_png("output.png", dst);

    std::cout << "Done. Result saved to output.png" << std::endl;
    return 0;
}

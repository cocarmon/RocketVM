#include <fstream>
#include <iostream>
#include <filesystem>

#include "engine/engine.h"
#include "engine/bit_manipulation.h"
#include "engine/memory.h"

void read_image_file(std::istream &in);
int read_image(const std::string &image_path);

int main(int argc, char *argv[])
{
    namespace fs = std::filesystem;

    // Resolve path relative to the executable’s directory.
    fs::path exeDir = fs::absolute(argv[0]).parent_path();
    fs::path imagePath = exeDir / "programs" / "monitor.obj";

    if (!fs::exists(imagePath))
    {
        std::cerr << "Missing image: " << imagePath << "\n";
        return 2;
    }
    read_image(imagePath.string().c_str());
    engine();
    return 0;
}

void read_image_file(std::istream &in)
{
    // origin tells us where in memory to place the image
    uint16_t origin = 0;
    in.read(reinterpret_cast<char *>(&origin), sizeof(origin));
    if (!in)
        return;
    origin = swap16(origin);

    // read as many words as will fit
    std::size_t max_read_words = MEMORY_MAX - origin;
    uint16_t *p = memory + origin;

    in.read(reinterpret_cast<char *>(p),
            static_cast<std::streamsize>(max_read_words * sizeof(uint16_t)));
    std::size_t words_read = static_cast<std::size_t>(in.gcount()) / sizeof(uint16_t);

    // convert file’s endian to host (LC-3 images are big-endian)
    for (std::size_t i = 0; i < words_read; ++i)
    {
        p[i] = swap16(p[i]);
    }
}

int read_image(const std::string &image_path)
{
    std::ifstream file(image_path, std::ios::binary);
    if (!file.is_open())
    {
        return 0;
    }

    read_image_file(file);
    return 1;
}

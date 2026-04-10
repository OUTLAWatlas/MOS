#include "mos.h"

#include <exception>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    try {
        const std::string inPath = (argc >= 2) ? argv[1] : "input.txt";
        const std::string outPath = (argc >= 3) ? argv[2] : "output.txt";

        MOS os(inPath, outPath);
        os.load();
    } catch (const std::exception& ex) {
        std::cerr << "MOS error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
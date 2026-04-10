#include "mos.h"
// completed phase 1, tested and working, next phase 2.. if any changes fallback to this commit and start again..
#include <exception>
#include <limits>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    bool launchedWithoutArgs = (argc < 2);

    try {
        std::string inPath;
        std::string outPath;

        if (launchedWithoutArgs) {
            std::cout << "MOS Simulator (Phase 1)\n";
            std::cout << "Input file path [default: input.txt]: ";
            std::getline(std::cin, inPath);
            if (inPath.empty()) {
                inPath = "input.txt";
            }

            std::cout << "Output file path [default: output.txt]: ";
            std::getline(std::cin, outPath);
            if (outPath.empty()) {
                outPath = "output.txt";
            }
        } else {
            inPath = argv[1];
            outPath = (argc >= 3) ? argv[2] : "output.txt";
        }

        MOS os(inPath, outPath);
        os.load();

        std::cout << "Simulation completed. Output written to: " << outPath << '\n';
    } catch (const std::exception& ex) {
        std::cerr << "MOS error: " << ex.what() << '\n';
        if (launchedWithoutArgs) {
            std::cout << "Press Enter to exit...";
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        return 1;
    }

    if (launchedWithoutArgs) {
        std::cout << "Press Enter to exit...";
        std::cin.get();
    }

    return 0;
}
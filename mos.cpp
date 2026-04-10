#include "mos.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>

namespace {
int decodeAddress(const char ir[4]) {
    if (!std::isdigit(static_cast<unsigned char>(ir[2])) ||
        !std::isdigit(static_cast<unsigned char>(ir[3]))) {
        return -1;
    }

    return (ir[2] - '0') * 10 + (ir[3] - '0');
}
}

MOS::MOS(const std::string& inPath, const std::string& outPath)
    : C(false), IC(0), SI(0) {
    inputFile.open(inPath);
    if (!inputFile.is_open()) {
        throw std::runtime_error("Failed to open input file: " + inPath);
    }

    outputFile.open(outPath, std::ios::out | std::ios::trunc);
    if (!outputFile.is_open()) {
        throw std::runtime_error("Failed to open output file: " + outPath);
    }

    init();
}

MOS::~MOS() {
    if (inputFile.is_open()) {
        inputFile.close();
    }
    if (outputFile.is_open()) {
        outputFile.close();
    }
}

void MOS::init() {
    for (auto& row : M) {
        std::fill(std::begin(row), std::end(row), ' ');
    }

    std::fill(std::begin(IR), std::end(IR), ' ');
    std::fill(std::begin(R), std::end(R), ' ');
    C = false;
    IC = 0;
    SI = 0;
}

void MOS::load() {
    std::string line;
    int m = 0;
    bool loadingProgram = false;

    while (std::getline(inputFile, line)) {
        if (line.rfind("$AMJ", 0) == 0) {
            init();
            m = 0;
            loadingProgram = true;
            continue;
        }

        if (line.rfind("$DTA", 0) == 0) {
            loadingProgram = false;
            startExecution();
            continue;
        }

        if (line.rfind("$END", 0) == 0) {
            loadingProgram = false;
            continue;
        }

        if (!loadingProgram) {
            continue;
        }

        for (std::size_t i = 0; i < line.size(); i += 4) {
            if (m >= 100) {
                throw std::runtime_error("Memory overflow while loading program.");
            }

            for (int j = 0; j < 4; ++j) {
                const std::size_t idx = i + static_cast<std::size_t>(j);
                M[m][j] = (idx < line.size()) ? line[idx] : ' ';
            }
            ++m;
        }
    }
}

void MOS::startExecution() {
    IC = 0;
    executeUserProgram();
}

void MOS::executeUserProgram() {
    while (IC >= 0 && IC < 100) {
        std::copy(std::begin(M[IC]), std::end(M[IC]), std::begin(IR));
        ++IC;

        if (IR[0] == 'H') {
            SI = 3;
            masterMode();
            break;
        }

        const int addr = decodeAddress(IR);
        if (addr < 0 || addr >= 100) {
            break;
        }

        const std::string opcode{IR[0], IR[1]};

        if (opcode == "LR") {
            std::copy(std::begin(M[addr]), std::end(M[addr]), std::begin(R));
        } else if (opcode == "SR") {
            std::copy(std::begin(R), std::end(R), std::begin(M[addr]));
        } else if (opcode == "CR") {
            C = std::equal(std::begin(R), std::end(R), std::begin(M[addr]));
        } else if (opcode == "BT") {
            if (C) {
                IC = addr;
            }
        } else if (opcode == "GD") {
            SI = 1;
            masterMode();
        } else if (opcode == "PD") {
            SI = 2;
            masterMode();
        } else {
            break;
        }
    }
}

void MOS::masterMode() {
    switch (SI) {
        case 1:
            readOperation();
            break;
        case 2:
            writeOperation();
            break;
        case 3:
            terminateOperation();
            break;
        default:
            break;
    }
    SI = 0;
}

void MOS::readOperation() {
    const int start = decodeAddress(IR);
    if (start < 0 || start >= 100) {
        return;
    }

    std::string line;
    if (!std::getline(inputFile, line)) {
        line.clear();
    }

    int row = start;
    std::size_t idx = 0;
    for (int word = 0; word < 10 && row < 100; ++word, ++row) {
        for (int col = 0; col < 4; ++col) {
            M[row][col] = (idx < line.size()) ? line[idx++] : ' ';
        }
    }
}

void MOS::writeOperation() {
    const int start = decodeAddress(IR);
    if (start < 0 || start >= 100) {
        outputFile << '\n';
        return;
    }

    for (int word = 0; word < 10; ++word) {
        const int row = start + word;
        if (row >= 100) {
            break;
        }
        for (int col = 0; col < 4; ++col) {
            outputFile << M[row][col];
        }
    }
    outputFile << '\n';
}

void MOS::terminateOperation() {
    outputFile << "\n\n";
}
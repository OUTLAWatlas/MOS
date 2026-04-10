#ifndef MOS_H
#define MOS_H

#include <fstream>
#include <string>

class MOS {
private:
    char M[100][4];
    char IR[4];
    char R[4];
    bool C;
    int IC;
    int SI;
    std::ifstream inputFile;
    std::ofstream outputFile;

    void init();
    void readOperation();
    void writeOperation();
    void terminateOperation();
    void masterMode();
    void executeUserProgram();

public:
    MOS(const std::string& inPath, const std::string& outPath);
    ~MOS();
    void load();
    void startExecution();
};

#endif
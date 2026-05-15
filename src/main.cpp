#include "TapeConfig.h"
#include "FileTape.h"
#include "ExternalSorter.h"

#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cout
            << "Usage: "
            << argv[0]
            << " <input_tape_file> <output_tape_file> [config_file]"
            << std::endl;

        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = argv[2];

    std::string configFile = "config.txt";

    if (argc >= 4) {
        configFile = argv[3];
    }

    try {
        TapeConfig config =
            TapeConfigLoader::load(configFile);

        FileTape inputTape(inputFile, config);
        FileTape outputTape(outputFile, config);

        ExternalSorter sorter(config);

        sorter.sort(inputTape, outputTape);

        std::cout << "Sorting completed successfully"
                  << std::endl;
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: "
                  << ex.what()
                  << std::endl;

        return 1;
    }

    return 0;
}
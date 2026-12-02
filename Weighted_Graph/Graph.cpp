#include "Graph.hpp"
#include <fstream>         // This will open the csv and read it in
#include <sstream>         // This wil seperate colums in the read csv

void Graph::read_CSV(const std::string filename) {
    std::ifstream data(filename);

    if (!data.is_open()) {
        std::cout << "read_CSV: failed to read file. \n";
        return;
    }

    std::stringstream ss(line);

    std::string origin;
    std::string destination_airport;
    std::string origin_city;
    std::string destination_city;
    std::string distance;
    std::string cost;
    
}










































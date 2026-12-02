#include "Graph.hpp"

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
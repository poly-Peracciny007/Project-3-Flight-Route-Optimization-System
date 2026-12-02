#include "Graph.hpp"
#include <fstream>         // This will open the csv and read it in
#include <sstream>         // This wil seperate colums in the read csv

void Graph::read_CSV(const std::string& filename) {

    std::ifstream data(filename); // Open the CSV file so its contents can be read.

    if (!data.is_open()) {
        std::cout << "read_CSV: failed to read file.\n";     // Stop execution if the file couldn't be opened.
        return;
    }

    std::string line;

    // Skip the header because it contains column names rather than flight data.
    std::getline(data, line);

    while (std::getline(data, line)) {                     // Process each flight individually so its information can be added to the graph.
        // Create a stream from the current row to separate its comma-delimited columns.
        std::stringstream ss(line);

        // Temporary strings hold each column's value before it is converted or stored.
        std::string origin;
        std::string destination_airport;
        std::string origin_city;
        std::string destination_city;
        std::string distance;
        std::string cost;

        // Extract each column separately so its information can be accessed individually.
        std::getline(ss, origin, ',');
        std::getline(ss, destination_airport, ',');
        std::getline(ss, origin_city, ',');
        std::getline(ss, destination_city, ',');
        std::getline(ss, distance, ',');
        std::getline(ss, cost, ',');

        // For each row (loop in this while loop) I will call the Airport and Flight constructors to make an Airport and Flight object for each row.
        Airport::Airport()
    }
}



int Graph::add_flight_to_adj_list(Flight) {      // Helper function that takes a Flight and adds it to the adj list 

}

int Graph::findAirportIndex(const std::string& airport_code) const {        // Finds the airports index in the vertices vector, -1 if its not there, this is used to check if the airport was already added to the adj list 
    for (int i = 0; i < vertices.length(); i++) {
        if (vertices[i].airport_code == airport_code) {
            return i;                                     // When the airport is in the vertices vector, it returns its index (not -1)
        }
    }
    return -1;              // This case represents when the airport isnt in the vertices vector yet
}



































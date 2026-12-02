// Inclusion Gaurds

#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <iostream>
#include <string>
#include <unordered_map>   // This will help store airports similarly to a hash table

#include "Airport.hpp"    // Include the seperate classes as this file is the main header file 
#include "Flight.hpp"

class Graph {
public:
    void read_CSV(const std::string filename);   // Reads in csv and .f/./df.g/d.fg

    int add_flight_to_adj_list(Flight);  // Int so we can troubleshoot (return 1)
    int findAirportIndex(const std::string& airport_code) const;



private:



    std::vector<Airport> vertices;                                           // vertices is a vector that contains an Airport object for each vertex
    std::vector<std::vector<std::string, int>> adjacency_list;               // adjacency_list is a vector that contains a Flight object for each edge, outer indices represent airports

}

#endif
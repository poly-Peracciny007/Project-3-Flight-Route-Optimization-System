// Inclusion Gaurds

#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <iostream>
#include <string>
#include <unordered_map>   // This will help store airports similarly to a hash table

#include "Airport.hpp"
#include "Flight.hpp"

class Graph {
public:
    void read_CSV(const std::string filename);   // Reads in csv and makes columns?


private:



    std::vector<Airport> vertices;                                           // vertices is a vector that contains an Airport object for each vertex
    std::vector<std::vector<std::string, int>> adjacency_list;               // adjacency_list is a vector that contains a Flight object for each edge 

}

#endif
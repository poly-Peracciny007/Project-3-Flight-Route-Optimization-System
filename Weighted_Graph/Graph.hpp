// Inclusion Gaurds
#include <vector>
#include <iostream>
#include <string>
#include <unordered_map>   // This will help store airports similarly to a hash table
#include <fstream>         // This will open the csv and read it in
#include <sstream>         // This wil seperate colums in the read csv

#ifndef GRAPH_HPP
#define GRAPH_HPP

class Graph {
public:
    void read_CSV(const std::string filename);   // Reads in csv and makes columns?


private:
class Airport {                  // Airport class makes the Airport object for the vertices vector
        public:
            std::string airport_code;
            std::string city;
            std::string state;
            Airport(std::string airport_code, std::string city, std::string state) {     // This constructor puts the variables in each airport object 
            }  
    };
class Flight {                  // Flight class makes the Flight object that represents each edge int the adjacency matrix
        public:
            std::string destination_airport;
            int distance;
            int cost;
            Flight(std::string destination_airport, int distance, int cost) {     // This constructor puts the variables in each Flight object 
            }  
    };

    std::vector<Airport> vertices;                                           // vertices is a vector that contains an Airport object for each vertex
    std::vector<std::vector<std::string, int>> adjacency_list;               // adjacency_list is a vector that contains a Flight object for each edge 

}

#endif
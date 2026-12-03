// Inclusion Gaurds

#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <iostream>
#include <string>

#include "Airport.hpp"    // Include the seperate classes as this file is the main header file 
#include "Flight.hpp"

class Graph {
public:
    void read_CSV(const std::string& filename);   // Reads in csv and calls many other functions below to populate the vertices and adjacency list vectors properly

    void add_flight_to_adj_list(int origin_index, const Flight& flight);           // Adds said flight to the departing airports adj list, not arriving airports adj list as this is a DIRECTED graph
    void add_airport_to_vertices(const Airport& airport);         // Calls findAirportIndex to see if this Airport is already a vertex, if not it gets added
    int findAirportIndex(const std::string& airport_code) const;   // Finds index of this Airport in the vertices vec, if none returns -1 to avoid duplicates

    void print_summary() const;  // Debugging tool
    const Airport* getAirport(const std::string& airport_code) const; // Verticies getter to test getOutboundFlights

    int getOutboundFlights(const Airport& airport) const;    // Counts the number of outgoing flights from this airport by counting its adj list elements 
    int getInboundFlights(const Airport& airport) const;   // Iterates through the entire adj list to find airports with flights arriving at this airport
    void printConnections() const;   // Prints the inbound, outbound, and total flights of each airport in the specified format

    double shortestPath(const std::string& start_airport, const std::string& end_airport, bool optimize_distance) const;

    void BFS(const std::string& start_airport, const std::string& end_airport) const;

    void Graph::shortestRoutesToState(const std::string& start_airport, const std::string& destination_state) const;




private:



    std::vector<Airport> vertices;                                   // vertices is a vector that contains an Airport object for each vertex
    std::vector<std::vector<Flight>> adjacency_list;       // adjacency_list is a vector that contains a Flight object for each edge, outer indices represent airports, inner represents outgoing flights

};

#endif
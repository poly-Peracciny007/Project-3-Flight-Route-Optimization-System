#include "Graph.hpp"
#include <iostream>

int main() {
    Graph graph;

    // 1. Graph Construction
    std::cout << "\n========== GRAPH CONSTRUCTION ==========\n";
    graph.read_CSV("airports.csv");
    graph.print_summary();

    // Test airport lookup
    const Airport* atl = graph.getAirport("ATL");

    if (atl != nullptr) {
        std::cout << "ATL has "
                  << graph.getOutboundFlights(*atl)
                  << " outbound flights.\n";
    }

    // 2. Airport Connectivity Analysis
    std::cout << "\n========== AIRPORT CONNECTIVITY ==========\n";
    graph.printConnections();


    // 3. Shortest and Cheapest Routes
    std::cout << "\n========== SHORTEST ROUTE ==========\n";
    graph.shortestPath("ATL", "BOS", true);


    std::cout << "\n========== CHEAPEST ROUTE ==========\n";
    graph.shortestPath("ATL", "BOS", false);


    // 4. Flight Route with Fewest Stops
    std::cout << "\n========== FEWEST STOPS ==========\n";
    graph.BFS("MCO", "BUF");


    // 5. Shortest Routes to a Destination State
    std::cout << "\n========== SHORTEST ROUTES TO TX ==========\n";
    graph.shortestRoutesToState("BUF", "TX");




    return 0;
}
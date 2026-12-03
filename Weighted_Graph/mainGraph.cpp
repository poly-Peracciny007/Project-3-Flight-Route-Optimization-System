#include "Graph.hpp"
#include <iostream>

int main() {
    Graph graph;

    graph.read_CSV("airports.csv");

    graph.print_summary();

    const Airport* atl = graph.getAirport("ATL");


    std::cout << "ATL has "
              << graph.getOutboundFlights(*atl)
              << " outbound flights.\n";

    graph.printConnections();



    graph.shortestPath("ATL", "BOS", true);
    graph.shortestPath("ATL", "BOS", false);

    return 0;
}

#include "Graph.hpp"
#include <iostream>

int main() {
    Graph graph;

    graph.read_CSV("airports.csv");

    graph.print_summary();

    return 0;
}
#include "Graph.hpp"
#include <fstream>         // This will open the csv and read it in
#include <sstream>         // This wil seperate colums in the read csv
#include <algorithm>
#include <limits>
#include <queue>
#include <functional>
#include <utility>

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
        std::string origin_airport;
        std::string destination_airport;
        std::string origin_city;
        std::string origin_state;
        std::string destination_city;
        std::string destination_state;
        std::string distance;
        std::string cost;

        // Extract each column separately so its information can be accessed individually.
        std::getline(ss, origin_airport, ',');
        std::getline(ss, destination_airport, ',');
        std::getline(ss, origin_city, ',');
        std::getline(ss, origin_state, ',');
        std::getline(ss, destination_city, ',');
        std::getline(ss, destination_state, ',');
        std::getline(ss, distance, ',');
        std::getline(ss, cost, ',');

        // For each row (loop in this while loop) I will call the Airport and Flight constructors to make an Airport and Flight object for each row.
        // Two airport object constructions will be attempted as the origin and destination airport could both be new
        Airport tmp_Airport_origin(origin_airport, origin_city, origin_state);       
        Airport tmp_Airport_destination(destination_airport, destination_city, destination_state);        
        
        // Now with these two candidate airports, we attempt to insert them into the vector, the helper methods will catch the many duplicates.
        add_airport_to_vertices(tmp_Airport_origin);
        add_airport_to_vertices(tmp_Airport_destination); 

        // These airports will be added to the vertices vector and a empty flights vertex in the adj list will be made as well if they are new, otherwise its skipped (done in helpers) 

        // This row also has the flights (edges) info, we need to add those as well:
        // Convert string airport to index for adj list traversal
        int origin_index = findAirportIndex(origin_airport);
        int destination_index = findAirportIndex(destination_airport);

        Flight tmp_flight_to_add(destination_index, std::stod(distance), std::stod(cost));  // temp flight we will be adding with a helper 
        add_flight_to_adj_list(origin_index, tmp_flight_to_add); 

    }
}

void Graph::add_airport_to_vertices(const Airport& airport) {      // Helper function that takes a airport from the csv row and adds it to the vertices vec if its not already in there. 
    if (findAirportIndex(airport.airport_code) != -1) {                    // Checks if the airport is already in the vertices list so it doesnt add duplicates
        return;
    }
    vertices.push_back(airport);
    adjacency_list.push_back(std::vector<Flight>());         // Creates empty list of flights for the new airport
}

int Graph::findAirportIndex(const std::string& airport_code) const {        // (helper) Finds the airports index in the vertices vector, -1 if its not there, this is used to check if the airport was already added to the adj list 
    for (int i = 0; i < vertices.size(); i++) {
        if (vertices[i].airport_code == airport_code) {
            return i;                                     // When the airport is in the vertices vector, it returns its index (not -1)
        }
    }
    return -1;              // This case represents when the airport isnt in the vertices vector yet
}




void Graph::add_flight_to_adj_list(int origin_index, const Flight& flight) {      // Helper function that takes a Flight and adds it to the adj list 
    // We dont need to worry about duplicates as we want to let the same airport have many flights to the same place, their weights may be different which we want
    // Outline states theres no negative weights we need to account for, we assume perfect input data

    // Since this is a DIRECTED graph, we want to only store outgoing flights, you cant buy a ticket for an arriving flight.
    adjacency_list[origin_index].push_back(flight);
}



int Graph::getOutboundFlights(const Airport& airport) const {    // Counts the number of outgoing flights from this airport by counting its adj list elements 
    int airport_index = findAirportIndex(airport.airport_code);
    if (airport_index == -1) {                        // Checks if the airport is vertices list 
        std::cout << "getOutboundFlights: Invalid airport\n";
        return -1;
    }

    // Now we know this airport exists, we can access its adj list and get its size to find how many outgoing flights it has.
    return adjacency_list[airport_index].size(); 
}


const Airport* Graph::getAirport(const std::string& airport_code) const {
    int index = findAirportIndex(airport_code);

    if (index == -1) {
        return nullptr;
    }

    return &vertices[index];
}


int Graph::getInboundFlights(const Airport& airport) const {   // Iterates through the entire adj list to find airports with flights arriving at this airport
    int arriving_flights_sum = 0;

    // Get the airport's code as an integer as the flight object stores it as an integer.
    int airport_code_integer = findAirportIndex(airport.airport_code);
    if (airport_code_integer == -1) {
        std::cout << "getInboundFlights: invalid airport\n";
        return -1;
    }
    // Two loops, i for outer airport vector, j for each flights vector 
    for (int i = 0; i < adjacency_list.size(); i++) {
        for (int j = 0; j < adjacency_list[i].size(); j++) {
            if (adjacency_list[i][j].destination_airport == airport_code_integer) {
                arriving_flights_sum++;
            }
        }
    }   
    return arriving_flights_sum;
}


void Graph::print_summary() const {    // Temp method to debug code 
    int total_flights = 0;

    for (const auto& flights : adjacency_list) {
        total_flights += flights.size();
    }

    std::cout << "Total airports: " << vertices.size() << '\n';
    std::cout << "Total flights: " << total_flights << '\n';
}



void Graph::printConnections() const {   // Prints the inbound, outbound, and total flights of each airport in the specified format
    std::vector<int> airport_order;     // Stores the original index of each airport
    std::vector<int> total_connections(vertices.size());    // Stores the total number of connections for each airport

    for (int i = 0; i < vertices.size(); i++) {    // Calculate the total connections for every airport by iterating through each

        int inbound = getInboundFlights(vertices[i]);
        int outbound = getOutboundFlights(vertices[i]);

        total_connections[i] = inbound + outbound;        // Add inbound and outbound flights together
        airport_order.push_back(i);        // Store the airport's index for sorting later.
    }

    std::sort(airport_order.begin(), airport_order.end(),    // Sort airport indices by total connections, highest to lowest

        [&total_connections](int a, int b) {
            return total_connections[a] > total_connections[b];
        });
    std::cout << "Airport\tInbound\tOutbound\tTotal\n";    // Print column headers


    for (int index : airport_order) {    // Print each airport using its sorted index
        int inbound = getInboundFlights(vertices[index]);
        int outbound = getOutboundFlights(vertices[index]);
        std::cout << vertices[index].airport_code << '\t' << inbound << '\t' << outbound << '\t' << total_connections[index] << '\n';
    }
}



double Graph::shortestPath(const std::string& start_airport, const std::string& end_airport, bool optimize_distance) const {
    // Find whether start and end are in the graph
    int start_index = findAirportIndex(start_airport);
    int end_index = findAirportIndex(end_airport);

    if (start_index == -1 || end_index == -1) {    // Cover if start or end arent in the graph 
        std::cout << "shortestPathByDistance: incorrect vertices\n";
        return -1;
    }

    if (start_index == end_index) {    // Cover if start is the same as the end 
        return 0;
    }

    std::vector<double> distances(vertices.size(), std::numeric_limits<double>::infinity());    // Initialize distancs with infinite values
    std::vector<bool> visited(vertices.size(), false);   // Track which airports have been finalized

    std::vector<int> previous(vertices.size(), -1);    // Store the previous airport in the shortest path, this will let us reconstruct the complete route later


    // Stores pairs of (cumulative weight, airport index)
    std::priority_queue<
        std::pair<double, int>,
        std::vector<std::pair<double, int>>,
        std::greater<std::pair<double, int>>    // greater<> makes this a min-priority queue

    > pq;

    
    pq.push({0.0, start_index}); // The starting airport has a  distance/cost of zero
    MinHeap<Edge> pq;    // Create a min heap of edges


    // Set the distance the the source with 0
    distances[start_index] = 0;
    
    //Insert the first edge in the heap
    pq.insert(Edge(start_index, 0));

    while (!pq.empty()) {
        // Get the vertex with the minimum distance 
        Edge e = pq.deleteMin();
        int current = e.neighbor;

        if (visited[current] == true) {
            continue;
        }

        // Mark the vertex as visited 
        visited[current] = true;

        // If we reached the destination - exit 
        if (current == end_index) {
            return distances[current];
        }

        for (const Edge& edge : adjacency_list[current]) {
            int neighbor = edge.neighbor;
            int weight = edge.weight;

            // Calculate the distancess through the current vertex
            int new_distance = distances[current] + weight;

            if (!visited[neighbor] && new_distance < distances[neighbor]) {
                distances[neighbor] = new_distance;
                
                pq.insert(Edge(neighbor, new_distance));
            }

        }
        return -1;
    }


}



















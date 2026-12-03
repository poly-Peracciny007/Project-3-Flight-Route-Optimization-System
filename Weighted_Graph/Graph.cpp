#include "Graph.hpp"
#include "MinHeap.hpp"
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

    // Find the starting and ending airports
    int start_index = findAirportIndex(start_airport);
    int end_index = findAirportIndex(end_airport);

    if (start_index == -1 || end_index == -1) {
        std::cout << "Invalid origin or destination airport.\n";
        return -1;
    }

    // Initialize distances and previous airport tracking
    std::vector<double> distances(vertices.size(), std::numeric_limits<double>::infinity());
    std::vector<int> previous(vertices.size(), -1);
    std::vector<int> previous_flight(vertices.size(), -1);

    MinHeap pq;  // Initalize minheap
    distances[start_index] = 0;
    pq.insert({0.0, start_index});

    while (!pq.empty()) {
        // Get the airport with the smallest cumulative weight
        std::pair<double, int> current_entry = pq.deleteMin();
        int current = current_entry.second;

        if (current_entry.first > distances[current]) {        // Skip outdated entries in the heap
            continue;
        }
        // Stop once the destination has been reached.
        if (current == end_index) {
            break;
        }
        // Examine all outgoing flights from the current airport.
        for (int i = 0; i < adjacency_list[current].size(); i++) {
            const Flight& flight = adjacency_list[current][i];

            int neighbor = flight.destination_airport;
            double weight = optimize_distance ? flight.distance : flight.cost;

            double new_distance = distances[current] + weight;

            // Update the best route to this neighboring airport.
            if (new_distance < distances[neighbor]) {
                distances[neighbor] = new_distance;
                previous[neighbor] = current;
                previous_flight[neighbor] = i;

                pq.insert({new_distance, neighbor});
            }
        }
    }
    // Check whether a route was found
    if (distances[end_index] == std::numeric_limits<double>::infinity()) {
        std::cout << "No route exists between these airports.\n";
        return -1;
    }

    // Reconstruct the path by working backward from the destination
    std::vector<int> path;
    for (int current = end_index; current != -1; current = previous[current]) {
        path.push_back(current);
    }

    std::reverse(path.begin(), path.end());

    // Calculate the total distance and cost of the selected route
    double total_distance = 0;
    double total_cost = 0;

    for (int i = 1; i < path.size(); i++) {
        int destination = path[i];
        int origin = previous[destination];

        const Flight& flight = adjacency_list[origin][previous_flight[destination]];

        total_distance += flight.distance;
        total_cost += flight.cost;
    }

    std::cout << (optimize_distance ? "Shortest route: " : "Cheapest route: ");    // Display the route
    for (int i = 0; i < path.size(); i++) {
        std::cout << vertices[path[i]].airport_code;

        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
    }
    std::cout << "\nTotal Distance: " << total_distance;
    std::cout << "\nTotal Cost: $" << total_cost << '\n';

    return distances[end_index];
}


void Graph::BFS(const std::string& start_airport, const std::string& end_airport) const {
    int start_index = findAirportIndex(start_airport);
    int end_index = findAirportIndex(end_airport);

    if (start_index == -1 || end_index == -1) {
        std::cout << "BFS: incorrect airport code\n";
        return;
    }
    if (start_index == end_index) {
        std::cout << "Origin and destination must be different.\n";
        return;
    }

    // Create a queue and the vector of discovered vertices
    std::queue<int> q;
    std::vector<bool> discovered(vertices.size(), false);
    std::vector<int> previous(vertices.size(), -1);
    std::vector<int> previous_flight(vertices.size(), -1);

    // Add the start vertex into the queue
    q.push(start_index);
    // Mark start index discovered
    discovered[start_index] = true;

    while (!q.empty()) {
        // Get the front value from the queue
        int current_index = q.front();
        q.pop();

        if (current_index == end_index) {
            break;
        }

        // Discover neighbors and add not discovered in the queue
        for (int i = 0; i < adjacency_list[current_index].size(); i++) {
            const Flight& flight = adjacency_list[current_index][i];
            int neighbor = flight.destination_airport;

            if (!discovered[neighbor]) {
                discovered[neighbor] = true;
                previous[neighbor] = current_index;
                previous_flight[neighbor] = i;
                q.push(neighbor);
            }
        }
    }

    if (!discovered[end_index]) {
        std::cout << "No route exists between these airports.\n";
        return;
    }

    // Reconstruct the path
    std::vector<int> path;

    for (int current = end_index; current != -1; current = previous[current]) {
        path.push_back(current);
    }

    std::reverse(path.begin(), path.end());

    // Calculate total distance and cost
    double total_distance = 0;
    double total_cost = 0;

    for (int i = 1; i < path.size(); i++) {
        int destination = path[i];
        int origin = previous[destination];

        const Flight& flight = adjacency_list[origin][previous_flight[destination]];

        total_distance += flight.distance;
        total_cost += flight.cost;
    }

    // Display results
    std::cout << "Route with the fewest stops:\n";

    for (int i = 0; i < path.size(); i++) {
        std::cout << vertices[path[i]].airport_code;

        if (i < path.size() - 1) {
            std::cout << " -> ";
        }
    }

    std::cout << "\nNumber of Stops: " << path.size() - 2;
    std::cout << "\nTotal Distance: " << total_distance;
    std::cout << "\nTotal Cost: $" << total_cost << '\n';
}

void Graph::shortestRoutesToState(const std::string& start_airport, const std::string& destination_state) const {

    int start_index = findAirportIndex(start_airport);

    if (start_index == -1) {
        std::cout << "Invalid origin airport.\n";
        return;
    }

    // Initialize distances and previous airport tracking.
    std::vector<double> distances(vertices.size(), std::numeric_limits<double>::infinity());
    std::vector<int> previous(vertices.size(), -1);
    std::vector<int> previous_flight(vertices.size(), -1);

    MinHeap pq;

    distances[start_index] = 0;
    pq.insert({0.0, start_index});

    // Run Dijkstra to find the shortest routes to all reachable airports.
    while (!pq.empty()) {

        std::pair<double, int> current_entry = pq.deleteMin();
        int current = current_entry.second;

        if (current_entry.first > distances[current]) {
            continue;
        }

        for (int i = 0; i < adjacency_list[current].size(); i++) {
            const Flight& flight = adjacency_list[current][i];

            int neighbor = flight.destination_airport;
            double new_distance = distances[current] + flight.distance;

            if (new_distance < distances[neighbor]) {
                distances[neighbor] = new_distance;
                previous[neighbor] = current;
                previous_flight[neighbor] = i;

                pq.insert({new_distance, neighbor});
            }
        }
    }

    // Find all reachable airports in the destination state.
    bool found_airport = false;

    for (int i = 0; i < vertices.size(); i++) {

        if (vertices[i].state != destination_state ||
            i == start_index ||
            distances[i] == std::numeric_limits<double>::infinity()) {
            continue;
        }

        found_airport = true;

        // Reconstruct the path.
        std::vector<int> path;

        for (int current = i; current != -1; current = previous[current]) {
            path.push_back(current);
        }

        std::reverse(path.begin(), path.end());

        // Calculate total distance and cost.
        double total_distance = 0;
        double total_cost = 0;

        for (int j = 1; j < path.size(); j++) {
            int destination = path[j];
            int origin = previous[destination];

            const Flight& flight = adjacency_list[origin][previous_flight[destination]];

            total_distance += flight.distance;
            total_cost += flight.cost;
        }

        // Display results.
        std::cout << "\nPath: ";

        for (int j = 0; j < path.size(); j++) {
            std::cout << vertices[path[j]].airport_code;

            if (j < path.size() - 1) {
                std::cout << " -> ";
            }
        }

        std::cout << "\nTotal Distance: " << total_distance;
        std::cout << "\nTotal Cost: $" << total_cost << '\n';
    }

    if (!found_airport) {
        std::cout << "No reachable airports found in " << destination_state << ".\n";
    }
}
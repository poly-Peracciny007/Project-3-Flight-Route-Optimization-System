// Inclusion Gaurds

#ifndef FLIGHT_HPP
#define FLIGHT_HPP

#include <string>


class Flight {                  // Flight class makes the Flight object that represents each edge int the adjacency matrix
    public:
        int destination_airport;   // int bc we use this to iterate through the outer layer of the adj list 
        double distance;
        double cost;
        
        Flight(int destination_airport, double distance, double cost);      // This constructor puts the variables in each Flight object 
          
};

#endif


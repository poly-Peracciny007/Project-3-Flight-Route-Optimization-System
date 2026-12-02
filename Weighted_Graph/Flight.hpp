// Inclusion Gaurds

#ifndef FLIGHT_HPP
#define FLIGHT_HPP

#include <string>


class Flight {                  // Flight class makes the Flight object that represents each edge int the adjacency matrix
    public:
        std::string destination_airport;
        int distance;
        int cost;
        
        Flight(std::string destination_airport, int distance, int cost);      // This constructor puts the variables in each Flight object 
          
};
// Inclusion Gaurds

#ifndef AIRPORT_HPP
#define AIRPORT_HPP

#include <string>


class Airport {                  // Airport class makes the Airport object for the vertices vector
    public:
        std::string airport_code;
        std::string city;
        std::string state;
        
        Airport(std::string airport_code, std::string city, std::string state);     // This constructor puts the variables in each airport object 
          
};

#endif
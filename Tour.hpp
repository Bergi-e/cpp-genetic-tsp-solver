//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-10.
//

#ifndef TOUR_HPP
#define TOUR_HPP

#include<vector>
#include<iostream>
#include<iomanip>

#include "City.hpp"

/**
 * This file defines the tour class
 * It represents a potential route in the Travelling Salesman problem
 * A Tour is a list of cities
 * Maintains its total distance and fitness score
 */
class Tour {

public:
    /**
     * Default Constructor
     * Creates an empty Tour
     */
    Tour();

    /**
     * Constructor to create the new shuffled tour
     * Initializes a tour using a master list of cities
     * Then shuffles the order randomly
     * @param masterCityList Reference to the vector containing pointers to all the cities
     */
    Tour(std::vector<City*>& masterCityList);






};


#endif //TOUR_HPP

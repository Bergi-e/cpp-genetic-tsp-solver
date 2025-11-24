//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-10.
//

#ifndef TOUR_HPP
#define TOUR_HPP

#include<vector>
#include<iostream>
#include<iomanip>

#include "City.hpp"

using namespace std;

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
    Tour(vector<City*>& masterCityList);


    /**
     * Gets the fitness score of the Tour
     * @return the fitness score as a double
    */
    double getFitness() const;

    /**
     * Gets the total distance of the tour
     * @return Total distance of the tour as a double
     */
    double getTotalDistance() const;

    /**
     * Gets the number of cities in the Tour
     * @return The number of cities as an int in the tour
     */
    int getTourSize() const;

    /**
     * Adds a pointer to a city to the end of the Tour
     * @param city A pointer to the city object that is added to the Tour
     */
    void addCity(City* city);

    /**
     * Gets the city at the specific index of the tour
     * @param index Position of the city that is retreived
     * @return A pointer to the city at that index
     */
    City* getCity(int index) const;

    /**
     * Sets the city at the index
     * replaces the old city at that index
     * @param index The position that is modified
     * @param city A pointer to the new city that will be replacing the old city
     */
    void setCity(int index, City* city);

    /**
     * Checks if a city is already in the tour
     * @param city A pointer to the city to check
     * @return True if the city is found in the Tour, otherwise false
     */
    bool containsCity(const City* city) const;

    /**
     * Calculates the total distance and fitness of the Tour
     * Iterates through ordered list of Cities
     * Sums distance from one city to the next
     * Fitness is calculated as 1 / totalDistance
     */
    void calculateDistanceAndFitness();

    /**
     * Randomly shuffles the order of cities in the Tour
     * Uses c++ standard library's shuffle algorithm to do this
     * Called by the constructor that has the master list of cities (second constructor)
     */
    void shuffleCities();

    /**
     * Overloads the << operator to print a Tour
     * Format: CityA->CityB-> .... ->CityA
     * @param os The output stream
     * @param tour The Tour object to output
     * @return A reference to the output stream
     */
    friend ostream& operator<<(ostream& os, const Tour& tour);

// private section
private:
    // List of pointers to the cities
    // Order of these pointers represent the route of the tour
    vector<City*> tourCities;

    // calculated fitness of this tour
    double fitness;

    // round trip distance for this tour
    double totalDistance;


};


#endif //TOUR_HPP

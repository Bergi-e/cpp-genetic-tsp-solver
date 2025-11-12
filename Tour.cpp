//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-11.
//

#include "Tour.hpp"

#include <algorithm>
#include <random>

/**
 * This file provides definitions for methods in Tour header file
 * Includes constructors, getters
 * Core logic for calculating a tour's distance, fitness, and shuffling city's order
 */

    // constants

    // the number of cities in the Tour
    int CITIES_IN_TOUR = 32;


    // constructors

/**
 * the default constructor
 * Creates an empty Tour
 * Initializes fitness and distance to 0
 */
Tour::Tour() : fitness(0.0), totalDistance(0.0) {
    // adding 32 cities to the Tour
    tourCities.reserve(CITIES_IN_TOUR);
}

/**
 * Constructor to create a new shuffled Tour
 * This constructor creates the initial random population
 * populates the Tour with all cities from the master list
 * Shuffles them and calculates initial distance and fitness
 * @param masterCityList A reference to the main vector containing pointers to all cities in the simulation
 */
Tour::Tour(std::vector<City*>& masterCityList)
    : tourCities(masterCityList), fitness(0.0), totalDistance(0.0) {

    // Shuffling the cities to create a random route.
    shuffleCities();

    // Calculating the distance and fitness of this new random route.
    calculateDistanceAndFitness();

    // * these two methods logic still needs to be added into this file *
}

        // getters

/**
 * Gets the fitness score of the Tour
 * @return The fitness as a double
 */
double Tour::getFitness() const {
    return this->fitness;
}

/**
 * Gets the total distance of the Tour
 * @return the total distance as a double
 */
double Tour::getTotalDistance() const {
    return this->totalDistance;
}

/**
 * Gets the number of cities currently in the Tour
 * @return The size of the Tour as an int
 */
int Tour::getTourSize() const {
    return static_cast<int>(this->tourCities.size());
}


// public methods


/**
 * Adds a pointer to a city to the end of the Tour
 * Used for building a child Tour during crossover
 * @param city The pointer referencing a city to be added
 */
void Tour::addCity(City* city) {
    this->tourCities.push_back(city);
}

/**
 * Gets the city at the specific index of the tour
 * @param index The position of the city the method will retreive
 * @return A pointer to the city at that index
 */
City* Tour::getCity(int index) const {
    return this->tourCities.at(index);
}

/**
 * Sets the city at the index chosen
 * Replaces the city at the index with the new city parameter
 * @param index index of the position to change
 * @param city A pointer to the new City to place at the index
 */
void Tour::setCity(int index, City* city) {
    this->tourCities.at(index) = city;
}













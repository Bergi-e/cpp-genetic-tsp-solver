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

/**
 * Checks if a city is already in the Tour
 * Prevents duplicates in crossover algorithm
 * @param city A pointer to the city to check for
 * @return True if the city is found in the Tour, otherwise false
 */
bool Tour::containsCity(const City* city) const {
    return std::find(tourCities.begin(), tourCities.end(), city) != tourCities.end();

}

/**
 * Calculates the total distance and fitness for the Tour
 */
void Tour::calculateDistanceAndFitness() {
    // if the Tour is empty or has only one city, distance is 0
    if (tourCities.empty() || tourCities.size() ==1) {
        this->totalDistance = 0.0;
        this->fitness = 0.0;
        return;
    }

    // setting a variable for current total distance of the Tour
    double currentTotalDistance = 0.0;

    // looping through all the cities in the tour
    for (size_t i = 0; i < tourCities.size()-1; ++i) {
        // adding distance from current city to the next city
        currentTotalDistance += tourCities[i]->getDistanceTo(*tourCities[i + 1]);
    }

    // add the distance from the last city back to the first city
    currentTotalDistance += tourCities.back()->getDistanceTo(*tourCities.front());

    // see the totalDistance
    this->totalDistance = currentTotalDistance;

    // calculating the fitness score
    // it is inverse of the distance

    // making sure distance is > 0
    if (this->totalDistance > 0) {
        this->fitness = 1.0 / totalDistance;
    } else {
        this->fitness = 0.0;
    }

}

/**
 * Randomly shuffles the order of the cities in the Tour
 */
void Tour::shuffleCities() {
    // creating a random device to seed the pseudo-random number generator
    std::random_device rd;

    // creating the pseudo-random number generator
    // seeding it with a random device
    std::mt19937 g(rd());

    // shuffle the vector in place using the generator
    std::shuffle(tourCities.begin(), tourCities.end(), g);
}

// friend function
/**
 * Overloads the << operator for printing of Tour
 * Prints the total distance and path
 * @param os the output stream
 * @param tour the Tour object to print
 * @return a reference to the output stream
 */
std::ostream& operator<<(std::ostream& os, const Tour& tour) {
    // setting precision for floating point value totalDistance
    os << "Distance: " << std::fixed << std::setprecision(2) << tour.totalDistance;

    // only printing the path if there are actually cities in the TOur
    if (!tour.tourCities.empty()) {
        os << "       (";

        for (size_t i = 0; i < tour.tourCities.size(); ++i) {
            os << *(tour.tourCities[i]) << "->";
        }

        // printing the starting city again to show the loop
        os << *(tour.tourCities.front()) << ")";
    }

    // resetting ostream flags to default
    os.unsetf(std::ios_base::floatfield);
    // reset the precesion to default
    os << std::setprecision(6);


    return os;
    }







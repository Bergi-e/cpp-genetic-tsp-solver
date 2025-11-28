//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-18.
//

#ifndef POPULATION_HPP
#define POPULATION_HPP

#include <random>
#include <vector>
#include "Tour.hpp"

using namespace std;

/**
 * Population represents a population of Tours
 * It can:
 * - Initialize the population,
 * - Select parents,
 * - produce children using crossover,
 * - Mutate certain tours,
 * - Evaluate fitness & Sort by fitness
 */
class Population
{

    vector<Tour> tours;
    vector<City*> masterCities;

    const int POPULATION_SIZE;
    const int PARENT_POOL_SIZE;
    const int NUMBER_OF_PARENTS;
    const double MUTATION_RATE;
    const double MUTATE_TOUR_FRACTION;
    const int NUMBER_OF_ELITES;
    mt19937 rng;

public:
    /**
    * Parameterized constructor for a Population
     * @param masterCityList Reference to the vectors containing pointers to all cities
     * @param populationSize Number of tours in population (default 30)
     * @param parentPoolSize Number of tours to select from for parent pool (default 5)
     * @param numOfParents Number of parents involved in crossover (default 2)
     * @param mutationRate Probability a city in a tour will be swapped (default 0.15)
     * @param mutateTourFraction Fraction of the population to undergo mutation (default 0.25)
     * @param numOfElites Number of best tours to carry over unchanged to next generation (default 1)
     */
    Population(vector<City*>& masterCityList,
               int populationSize = 30,
               int parentPoolSize = 5,
               int numOfParents = 2,
               double mutationRate = 0.15,
               double mutateTourFraction = 0.25,
               int numOfElites = 1);

    /**
     * Initializes the population with random tours
     * Clears any existing tours and creates a new set of shuffled tours
     * Calls evaluateAll() to sort them by fitness immediately
     */
    void initialize();

    /**
     * Performs one generation
     * Replaces the current population with the new generation
     */
    void evolveOneGeneration();

    /**
     * Executes best tour in the population (Elite)
     * (Population assumed to be sorted)
     * @return Reference to the Tour object with the highest fitness
     */
    Tour& getElite();

    /**
     * Gets total distance of best tour (Elite)
     * @return Distance of the elite tour as a double
     */
    double getEliteDistance() const;

    /**
     * Gets the distance of the best tour that isn't elite
     * @return Distance of the best non-elite tour as a double
     */
    double getBestNonEliteDistance() const;

    /**
     * Gets current number of tours in the population
     * @return Size of the population as an int
     */
    int size() const;

    /**
     * Gets a reference to the list of tours
     * @return Constant reference to the vector of Tours
     */
    const vector<Tour>& getTours() const;

private:
    // Helper selection
    const Tour& selectParent();

    // Helper crossover
    // FIX: Changed signature to accept pointers to avoid copying and match usage in evolveOneGeneration
    Tour crossoverParents(const vector<const Tour*>& parents);

    // Helper mutation
    void mutateTour(Tour& tour);

    // Evaluate the fitness of all tours
    void evaluateAll();

};

#endif //POPULATION_HPP
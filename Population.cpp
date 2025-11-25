//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-18.
//

#include "Population.hpp"
#include <algorithm>
#include <random>

/**
 * This file implements the core logic for the Genetic Algorithm
 * for the Travelling Salesman problem. Manages a collection of
 * tours, selects the best ones, performs crossover / mutation
 * to create a new generation and repeats this.
 */


/**
 * Constructor
 * Initializes all constant parameters and the random number generator
 */
Population::Population(std::vector<City*>& masterCityList,
                       int populationSize,
                       int parentPoolSize,
                       int numOfParents,
                       double mutationRate,
                       double mutateTourFraction,
                       int numOfElites)
    : masterCities(masterCityList),
      POPULATION_SIZE(populationSize),
      PARENT_POOL_SIZE(parentPoolSize),
      NUMBER_OF_PARENTS(numOfParents),
      MUTATION_RATE(mutationRate),
      MUTATE_TOUR_FRACTION(mutateTourFraction),
      NUMBER_OF_ELITES(numOfElites),
      // Initialize the random number generator
      rng(std::random_device{}()) {

    // Pre-allocate memory for the tours vector to avoid reallocations.
    tours.reserve(POPULATION_SIZE);
}

/**
 * Initializes the population with random tours
 * Creates a new, randomly shuffled tour for every spot in the population
 */
void Population::initialize() {
// clearing any existing tours
tours.clear();

    // loop to create the tours
    for (int i = 0; i < POPULATION_SIZE; ++i) {
        tours.emplace_back(masterCities);
    }

    // after initialization evaluate and sort the population
    evaluateAll();

}














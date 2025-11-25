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

/**
 * Executes one cycle of the genetic algorithm (one generation)
 */
void Population::evolveOneGeneration() {

    // preparing the container for the next generation
    std::vector<Tour> nextGeneration;
    nextGeneration.reserve(POPULATION_SIZE);

    // copying the top ranked tours
    for (int i = 0; i < NUMBER_OF_ELITES; ++i) {
        nextGeneration.push_back(std::move(tours[i]));
    }

        // fill the remaining slots with children
    while (nextGeneration.size() < POPULATION_SIZE) {
        std::vector<const Tour*> parents;
        for (int i = 0; i < NUMBER_OF_PARENTS; ++i) {
            parents.push_back(&selectParent());
        }
        // creating the child (the new tour)
        Tour child = crossoverParents({parents.begin(), parents.end()});

        // adding the child to the next generation
        nextGeneration.push_back(std::move(child));
    }

    // updating the population with the new generation
    tours = std::move(nextGeneration);

    // apply mutation to a fraction of the non-elite tours
    size_t toursToMutate = static_cast<size_t>(POPULATION_SIZE * MUTATE_TOUR_FRACTION);

    // not mutating the elite
    size_t startIndex = std::min((size_t)NUMBER_OF_ELITES, tours.size());

    // Iterate over the tours that are candidates for mutation
    for (size_t i = startIndex; i < startIndex + toursToMutate && i < tours.size(); ++i) {
        mutateTour(tours[i]);
    }
        // finalize the generation
        evaluateAll();

}

// Helper Functions

/**
 * Selects a parent
 * a small subset of the population is selected, and the fittest
 * one in the subset is selected as the parent
 * @return
 */
const Tour& Population::selectParent() {
    // picking random indices from the population
    std::uniform_int_distribution<int> dist(0, POPULATION_SIZE-1);
    // get the first candidate from the pool
    const Tour* bestInPool = &tours.at(dist(rng));

    // Compare with the rest of the pool members
    for (int i = 1; i < PARENT_POOL_SIZE; ++i) {
        const Tour* candidate = &tours.at(dist(rng));
        // picking the tour with greater fitness.
        if (candidate->getFitness() > bestInPool->getFitness()) {
            bestInPool = candidate;
        }
    }

    return *bestInPool;



}











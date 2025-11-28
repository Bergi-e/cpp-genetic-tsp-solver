//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-18.
//

#include "Population.hpp"
#include <algorithm>
#include <random>

using namespace std;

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
Population::Population(vector<City*>& masterCityList,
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
      rng(random_device{}()) {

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
    vector<Tour> nextGeneration;
    nextGeneration.reserve(POPULATION_SIZE);

    // copying the top ranked tours
    for (int i = 0; i < NUMBER_OF_ELITES; ++i) {
        if (i < static_cast<int>(tours.size())) {
            nextGeneration.push_back(tours[i]); // Keep a copy, don't move if we need to read from 'tours' later (selection)
        }
    }

    // fill the remaining slots with children
    // FIX: cast .size() to int to avoid warning
    while (static_cast<int>(nextGeneration.size()) < POPULATION_SIZE) {
        vector<const Tour*> parents;
        parents.reserve(NUMBER_OF_PARENTS);

        for (int i = 0; i < NUMBER_OF_PARENTS; ++i) {
            parents.push_back(&selectParent());
        }

        // creating the child (the new tour)
        // FIX: Pass the vector 'parents' directly. Do not use {begin, end} logic.
        Tour child = crossoverParents(parents);

        // adding the child to the next generation
        nextGeneration.push_back(move(child));
    }

    // updating the population with the new generation
    tours = move(nextGeneration);

    // apply mutation to a fraction of the non-elite tours
    size_t toursToMutate = static_cast<size_t>(POPULATION_SIZE * MUTATE_TOUR_FRACTION);

    // not mutating the elite
    size_t startIndex = static_cast<size_t>(NUMBER_OF_ELITES);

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
    uniform_int_distribution<int> dist(0, static_cast<int>(tours.size()) - 1);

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

/**
 * Creates a child tour by crossing over traits from two parents
 * Crossover logic:
 * 1. Select a random index
 * 2. Copy cities from parent 1 up to that index
 * 3. Fill remaining spots with cities from parent 2 (skip duplicates)
 *
 * @param parents Vector containing POINTERS to parent Tours (>2)
 * @return Child Tour object
 */
Tour Population::crossoverParents(const vector<const Tour*>& parents) {
    if (parents.size() < 2) {
        // Handle edge case: return empty or copy of first parent
        return parents.empty() ? Tour() : *parents[0];
    }

    // FIX: Dereference pointers to get the Tour objects
    const Tour& parent1 = *parents[0];
    const Tour& parent2 = *parents[1];
    Tour child;

    int tourSize = parent1.getTourSize();

    uniform_int_distribution<int> dist(0, tourSize - 1);
    int crossoverIndex = dist(rng);

    for (int i = 0; i <= crossoverIndex; ++i) {
        child.addCity(parent1.getCity(i));
    }

    for (int i = 0; i < tourSize; ++i) {
        City* cityToCheck = parent2.getCity(i);
        if (!child.containsCity(cityToCheck)) {
            child.addCity(cityToCheck);
        }
    }

    child.calculateDistanceAndFitness();

    return child;
}

/**
 * Randomly mutates a tour by swapping adjacent cities
 * Iterates through every city in the tour,
 * so if a random value is less than MUTATION_RATE, that
 * city is swapped with its neighbor
 *
 * @param tour The tour to mutate
 */
void Population::mutateTour(Tour& tour)
{
    int size = tour.getTourSize();
    if (size < 2) return; // Cannot swap if less than 2 cities

    uniform_real_distribution<double> dist(0.0, 1.0);

    bool mutated = false;

    for (int i = 0; i < size; ++i) {
        if (dist(rng) < MUTATION_RATE) {
            int neighborIndex = (i + 1) % size;

            City* currentCity;
            City* neighborCity;

            currentCity = tour.getCity(i);
            neighborCity = tour.getCity(neighborIndex);

            tour.setCity(i, neighborCity);
            tour.setCity(neighborIndex, currentCity);

            mutated = true;
        }
    }

    if (mutated) {
        tour.calculateDistanceAndFitness();
    }
}

/**
 * Updates the fitness of all tours and sorts the population
 * The fittest tour (shortest distance) will be at index 0
 */
void Population::evaluateAll() {
    for (Tour& t : tours) {
        t.calculateDistanceAndFitness();
    }

    // Higher fitness (1/distance) means a better tour
    sort(tours.begin(),
        tours.end(),
        [](const Tour& a,
                const Tour& b) {
        return a.getFitness() > b.getFitness();
    });
}

/**
 * Returns the best tour in the population (Elite)
 * (Assumes evaluteAll was already called)
 */
Tour& Population::getElite() {
    return tours.front();
}

/** Returns the distance of the best tour */
double Population::getEliteDistance() const {
    if (tours.empty()) return 0.0;
    return tours.front().getTotalDistance();
}

/**
 * Returns the distance of the best non-elite tour
 * If NUMBER_OF_ELITES == 1, returns the distance
 * of the tour at index 1
 */
double Population::getBestNonEliteDistance() const {
    // FIX: cast .size() to int or compare with size_t
    if (tours.size() > static_cast<size_t>(NUMBER_OF_ELITES)) {
        return tours[NUMBER_OF_ELITES].getTotalDistance();
    }

    if (!tours.empty()) {
        return tours.back().getTotalDistance();
    }
    return 0.0;
}

/** Returns the current size of the population */
int Population::size() const {
    return static_cast<int>(tours.size());
}

/** Returns the reference to the list of tours */
const vector<Tour>& Population::getTours() const {
    return tours;
}
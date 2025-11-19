//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-18.
//

#ifndef POPULATION_HPP
#define POPULATION_HPP

#include <random>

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
    const mt19937 rng;

public:
    Population(vector<City*>& masterCityList,
        int populationSize = 30,
        int parentPoolSize = 5,
        int numOfParents = 2,
        double mutationRate = 0.15,
        double mutateTourFraction = 0.25,
        int numOfElites = 1);

    // Initialize the population
    void initialize();

    // Perform one generation
    void evolveOneGeneration();

    // Getters for elite and best non-elite
    Tour& getElite();
    double getEliteDistance() const;
    double getBestNonEliteDistance() const;

    // Num of tours in population
    int size() const;

    // For sorted tours
    const vector<Tour>& getTours() const;

private:
    // Helper selection
    const Tour& selectParent();

    // Helper crossover
    Tour crossoverParents(const vector<Tour>& parents);

    // Helper mutation
    void mutateTour(Tour& tour);

    void evaluateAll();

};

#endif //POPULATION_HPP

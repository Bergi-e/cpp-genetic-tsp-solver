//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-18.
//

#ifndef POPULATION_HPP
#define POPULATION_HPP

#include "Tour.hpp"

using namespace std;

class Population {
    public:
    Population(vector<City*>& masterCityList,
        int populationSize = 30,
        int parentPoolSize = 5,
        int numOfParents = 2,
        double mutationRate = 0.15,
        double mutateTourFraction = 0.25,
        int numOfElites = 1);

    void initialize();

    void evolveOneGeneration();

    Tour& getElite();
    double getEliteDistance() const;
    double getBestNonEliteDistance() const;

    int size() const;

    const vector<Tour>& getTours() const;

private:

};

#endif //POPULATION_HPP

//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-27.
//

#ifndef SINGLETONFACADE_HPP
#define SINGLETONFACADE_HPP

#include "City.hpp"
#include "Population.hpp"

using namespace std;

constexpr int NUMBER_OF_CITIES = 20;
constexpr int POPULATION_SIZE = 500;
constexpr double IMPROVEMENT_FACTOR = 2.0;
constexpr int CITY_COORD_MAX = 1000;

class SingletonFacade {

    SingletonFacade();

    vector<City*> masterCityList;
    Population* population;
    double baseDistance;

    void initializeCities();
    void printReport(int iteration,
        bool isNewElite,
        double currentEliteDistance,
        double baseDist,
        double nonEliteDist);

public:



};

#endif //SINGLETONFACADE_HPP

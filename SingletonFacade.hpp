//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-27.
//

#ifndef SINGLETONFACADE_HPP
#define SINGLETONFACADE_HPP

#include "City.hpp"
#include "Population.hpp"

using namespace std;

/** Algorithm constants */
constexpr int NUMBER_OF_CITIES = 20;
constexpr int POPULATION_SIZE = 500;
constexpr double IMPROVEMENT_FACTOR = 2.0;
constexpr int CITY_COORD_MAX = 1000;
constexpr int ITERATION_LIMIT = 1000;

/**
 * SingletonFacade acts as the primary interface
 * for running the Genetic Algorithm
 * Hides the complexity of population management
 * and evolution loops
 * Also implements the Singleton design pattern
 */
class SingletonFacade {
    SingletonFacade();

    vector<City*> masterCityList;
    Population* population;
    double baseDistance;

    /**
     * Initializes master list of cities
     * Creates random cities with coordinates between 0 and CITY_COORD_MAX
     */
    void initializeCities();

    /**
     * Prints the iteration report
     * Displays whether a new elite was found, the current best distance,
     * and the improvement factor over the base distance
     * @param iteration Current iteration number
     * @param isNewElite Boolean flag if a new best distance was found
     * @param currentEliteDistance Distance of the current best tour
     * @param baseDist Starting best distance
     * @param nonEliteDist Distance of the best non-elite tour
     */
    void printReport(int iteration,
        bool isNewElite,
        double currentEliteDistance,
        double baseDist,
        double nonEliteDist);

public:
    /**
     * Static method to get a single instance of the class
     * @return Reference to SingletonFacade instance
     */
    static SingletonFacade& getInstance();

    /** To prevent cloning */
    SingletonFacade(const SingletonFacade&) = delete;

    /** To prevent assignment */
    SingletonFacade& operator=(const SingletonFacade&) = delete;

    /** Runs the genetic algorithm until improvement factor is reached */
    void run();

    /** Destructor */
    ~SingletonFacade();

};

#endif //SINGLETONFACADE_HPP

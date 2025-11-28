//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-25.
//

#include "SingletonFacade.hpp"
#include <iostream>
#include <iomanip>
#include <random>
#include <string>

using namespace std;

SingletonFacade::SingletonFacade() :
    population(nullptr),
    baseDistance(0.0) {
}

SingletonFacade::~SingletonFacade() {
    delete population;
    for (City* city : masterCityList) {
        delete city;
    }
    masterCityList.clear();
}

SingletonFacade& SingletonFacade::getInstance() {
    static SingletonFacade instance;
    return instance;
}

void SingletonFacade::initializeCities() {
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> dist(0.0, static_cast<double>(CITY_COORD_MAX));

    masterCityList.clear();
    masterCityList.reserve(NUMBER_OF_CITIES);

    for (int i = 0; i < NUMBER_OF_CITIES; ++i) {
        string name = "City_" + to_string(i);
        masterCityList.push_back(new City(name, dist(gen), dist(gen)));
    }
}

void SingletonFacade::run() {
    initializeCities();
    population = new Population(masterCityList, POPULATION_SIZE);
    population->initialize();

    Tour originalElite = population->getElite();
    baseDistance = originalElite.getTotalDistance();

    double currentBestDistance = baseDistance;
    double currentNonEliteDistance = population->getBestNonEliteDistance();

    cout << "Original elite: Distance: " << fixed << setprecision(2) << baseDistance << endl;
    cout << originalElite << endl;
    cout << "STARTING ALGORITHM ---" << endl;

    int iteration = 0;
    bool achievedGoal = false;

    while (iteration < ITERATION_LIMIT) {

        population->evolveOneGeneration();

        double newEliteDistance = population->getEliteDistance();
        bool newEliteFound = false;

        if (newEliteDistance < currentBestDistance) {
            currentBestDistance = newEliteDistance;
            newEliteFound = true;
        }

        currentNonEliteDistance = population->getBestNonEliteDistance();

        printReport(iteration, newEliteFound, currentBestDistance, baseDistance, currentNonEliteDistance);

        if ((baseDistance / currentBestDistance) >= IMPROVEMENT_FACTOR) {
            achievedGoal = true;
            break;
        }

        iteration++;
    }

    cout << "--- FINISHED ALGORITHM ---" << endl;
    cout << "Total iterations: " << iteration << endl;

    cout << "Original elite:" << endl;
    cout << "Distance: " << fixed << setprecision(2) << baseDistance << "\t\t" << originalElite << endl;
    cout << endl;

    cout << "Best elite:" << endl;
    cout << "Distance: " << fixed << setprecision(2) << currentBestDistance << "\t\t" << population->getElite() << endl;
    cout << endl;

    if (achievedGoal) {
        cout << "Improvement factor reached!" << endl;
    } else {
        cout << "Iteration limit reached before improvement factor." << endl;
    }

    cout << "Improvement factor: " << fixed << setprecision(5) << (baseDistance / currentBestDistance) << endl;
}

void SingletonFacade::printReport(int iteration,
                                  bool isNewElite,
                                  double currentEliteDistance,
                                  double baseDist,
                                  double nonEliteDist) {

    double improvement = baseDist / currentEliteDistance;

    cout << "Iteration: " << iteration << endl;

    if (isNewElite) {
        cout << "NEW ELITE FOUND:" << endl;
        cout << "Distance: " << fixed << setprecision(2) << currentEliteDistance << endl;
    } else {
        cout << "Elite distance: " << fixed << setprecision(2) << currentEliteDistance << endl;
        cout << "Best non-elite distance: " << fixed << setprecision(2) << nonEliteDist << endl;
    }

    cout << "Improvement over base: " << fixed << setprecision(5) << improvement << endl;
    cout << endl;
}
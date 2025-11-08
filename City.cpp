//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-08.
//

#include "City.hpp"

/**
 * This file contains definitions of methods declared in City.hpp
 * Includes constructor, getter methods and city properties
 * Distance calculation method
*/

/**
 * Parameterized constructor for a City
 * initializes the city's name, x-cord and y-cord
 * Initializer list used for efficient member initialization
*/
City::City(std::string name, double x, double y)
    : name(std::move(name)), x(x), y(y) {

}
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


// Implementation of the getter methods


/**
 * Gets the name of the city
 * @return A constant reference to the city's name
 */
const std::string& City::getName() const {
    return this->name;
}

/**
 * Gets the x-coordinate of the city
 * @return The city's x-coordinate
 */
double City::getX() const {
    return this->x;
}

/**
 * Gets the y-coordinate of the city
 * @return The city's y-coordinate
 */
double City::getY() const {
    return this->y;
}


















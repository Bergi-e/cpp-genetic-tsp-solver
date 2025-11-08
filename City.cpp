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


// All the public methods


/**
 * Calculates the Euclidean distance to another city.
 * The distance formula is sqrt((x2 - x1)^2 + (y2 - y1)^2).
 * @param otherCity The other city to which the distance is calculated.
 * @return The calculated distance as a double.
 */
double City::getDistanceTo(const City& otherCity) const {
    // calculating the difference between x and y cords
    double deltaX = this->x - otherCity.x;
    double deltaY = this->y - otherCity.y;

    // Squaring the differences and adding them up, then putting them under a square root
    return std::sqrt(std::pow(deltaX,2) + std::pow(deltaY,2));
}



/**
 * Overloads the << operator for easy printing of a City object.
 * Friend Function
 * @param os The output stream .
 * @param city The City object to output.
 * @return A reference to the output stream.
 */
    std::ostream& operator<<(std::ostream& os, const City& city) {
    // formatting output to show city's name
    os << city.name;

    return os;
}















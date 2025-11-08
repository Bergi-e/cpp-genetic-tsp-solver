//
// Created by Baltaj Bhandal and Jayden Bergstrome on 2025-11-07.
//

#ifndef CITY_HPP
#define CITY_HPP

#include <string>
#include <cmath>
#include <iostream>

/**
 * This file defines the City class
 * Represents a single location in the Traveling Salesman Problem
 * Stores the city's name
 * Stores the city's 2d coordinates (x,y) format
 * Has method to calculate the Euclidean distance to another city
 */
class City {

public:

    /**
     * Parameterized constructor for a City.
     * @param name The name of the city
     * @param x The x-coordinate of the city (in the range [0, 1000]).
     * @param y The y-coordinate of the city (in the range [0, 1000]).
     */
    City(std::string name, double x, double y);

    /**
     * Gets the name of the city
     * @return Constant reference to city's name
     */
    const std::string& getName() const;

    /**
     * Gets the x-coordinate of the city
     * @return  The city's x-coordinate
     */
    double getX() const;

    /**
     *  Gets the y-coordinate of the city
     * @return The city's y-coordinate
     */
    double getY() const;

    /**
     * Calculates the Euclidean distance to another city.
     * The distance formula is sqrt((x2 - x1)^2 + (y2 - y1)^2).
     * @param otherCity The other city to which the distance is calculated.
     * @return The calculated distance as a double.
     */
    double getDistanceTo(const City& otherCity) const;

    /**
     * Overloads the << operator for easy printing of a City object.
     * @param os The output stream .
     * @param city The City object to output.
     * @return A reference to the output stream.
     */
    friend std::ostream& operator<<(std::ostream& os, const City& city);


private:

    // the city's name
    std::string name;

    // the city's x-coordinate
    double x;

    // the city's y-coordinate
    double y;


};

#endif //CITY_HPP

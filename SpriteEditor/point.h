#ifndef POINT_H
#define POINT_H

#include <QPoint>
/**
 * This class represents a point object that contains an x and y value to be used with the sprite editor program.
 * @author Alex Goff and Drew Broadbent
 * @date March 25th, 2025
 * Reviewed by: Marcus Walker
 */

class Point {
private:
    int x;
    int y;
public:
    // ========================== Rule of threes ==========================

    /**
     * Point constructor, initializes a default point object with x = 0 and y = 0.
     */
    Point();

    /**
     * Point copy constructor.
     */
    Point(const Point& other);

    /**
     * Create a Point object from QPoint object
     * @param other
     */
    Point(const QPoint& other);

    Point& operator=(const Point& other);

    /**
     * Point destructor.
     */
    ~Point();

    /**
     * Point constructor, initializies a point objects with the given x and y values.
     * @param x
     * @param y
     */
    Point(int x, int y);

    // ========================== Methods ==========================

    /**
     * Retrieves the point's X value
     */
    int getX();

    /**
     * Retrieves the point's Y value
     */
    int getY();

    /**
     * Returns a point located directly to the left of this point.
     */
    Point* left();

    /**
     * Returns a point located directly to the right of this point.
     */
    Point* right();

    /**
     * Returns a point located directly above this point.
     */
    Point* above();

    /**
     * Returns a point located directly below this point.
     */
    Point* below();
};

#endif // POINT_H

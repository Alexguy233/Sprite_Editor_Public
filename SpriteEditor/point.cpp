#include "point.h"

Point::Point(): x(0), y(0) {}

Point::Point(int x, int y): x(x), y(y) {}

Point::Point(const Point& other): x(other.x), y(other.y) {}

Point::Point(const QPoint& other): x(other.x()), y(other.y()) {}

Point& Point::operator=(const Point& other){
    x = other.x;
    y = other.y;
    return *this;
}

Point::~Point() {}

// Methods

int Point::getX() {
    return x;
}

int Point::getY() {
    return y;
}

Point* Point::left() {
    return new Point(x-1, y);
}

Point* Point::right() {
    return new Point(x+1, y);
}

Point* Point::above() {
    return new Point(x, y-1);
}

Point* Point::below() {
    return new Point(x, y+1);
}

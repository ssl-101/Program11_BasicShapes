#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "BasicShape.h"
#include <cmath>
#include <stdexcept>
#include <string>

//invariant for Rectangle;
// length and width are finite and > 0; area equals length * width.
class Rectangle :
public BasicShape {
private:
    double length;
    double width;

public:
    Rectangle(double l, double w, const std::string& n = "Rectangle")
    : BasicShape(n, 0.0), length(0.0), width(0.0) {
    if (!std::isfinite(l) || l <= 0.0 || !std::isfinite(w) || w <= 0.0) {
        throw std::invalid_argument( "length and width must be finite and > 0.");
    }
    length = l;
    width = w;
    calcArea();

    }
    double getLength() const { return length; }
    double getWidth() const { return width; }

    // marked virtual so Square can override it and keep all sides equal.
    virtual void setLength(double l) {
        if (!std::isfinite(l) || l <= 0.0) {
            throw std::invalid_argument("Length must be finite and > 0.");
        }
        length = l;
        calcArea();
    }
    // Marked virtual so square can override it too.
    virtual void setWidth(double w) {
        if (!std::isfinite(w) || w <= 0.0) {
            throw std::invalid_argument("Width must be finite and > 0.");
        }
        width = w;
        calcArea();
    }

    void calcArea() override {
        double newArea = length * width;
        if (!std::isfinite(newArea)) {
            throw std::invalid_argument("Calculated retangle area is not finite.");
        }
        setArea(newArea);
    }
};

#endif
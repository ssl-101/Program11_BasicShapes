#ifndef CIRCLE_H
#define CIRCLE_H

#include "BasicShape.h"
#include <cmath>
#include <stdexcept>
#include <string>

//Invariant for Circle
//xCenter, yCenter, and radius are finite; radius > 0;
// and area equals PI * radius * radius.
class Circle : 
public BasicShape {
private:
    double xCenter;
    double yCenter;
    double radius;

public:
    Circle(double x, double y, double r, const std::string& n = "Circle")
        : BasicShape(n, 0.0), xCenter(0.0), yCenter(0.0), radius(0.0) {
        if (!std::isfinite(x) || !std::isfinite(y)) {
            throw std::invalid_argument( "Center must be finite.");
        }
        if (!std::isfinite(r) || r <= 0.0) {
            throw std::invalid_argument("Radius must be greater than 0.");
        }

        xCenter = x;
        yCenter = y;
        radius = r;
        calcArea(); // compute area
    }

    double getXCenter() const { return xCenter; }
    double getYCenter() const { return yCenter; }
    double getRadious() const { return radius; }

    //moving the center does not chage the circles size or area.
    void setXCenter(double x) {
        if (!std::isfinite(x)) {
            throw std::invalid_argument("xCenter must be finite.");
        }
        xCenter = x;
    }

    void setYcenter(double y) {
        if (!std::isfinite(y)) {
            throw std::invalid_argument("yCenter must be finite.");
        }
        yCenter = y;
    }
    // changing radius changes area, so recalculate before fininshing.
    void setRadius(double r) {
        if (!std::isfinite(r) || r <=0.0) {
            throw std::invalid_argument("Radius must be greater than 0.");
        }
        radius = r;
        calcArea();
    }
    void calcArea() override {
        const double PI = 3.14159265358979323846;
        double newArea = PI * radius * radius;
        if (!std::isfinite(newArea)) {
            throw std::invalid_argument("Calculated circle area is not finite.");
        }
        setArea(newArea);
    }


    
};
#endif
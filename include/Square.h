#ifndef SQUARE_H
#define SQUARE_H

#include "Rectangle.h"
#include <cmath>
#include <stdexcept>
#include <string>

//side > 0 and finite; side == getLength() == getWidth(); area == side * side.
class Square : public Rectangle {
private:
    double side;

public:
    Square(double s, const std::string& n = "Square")
        : Rectangle(s, s, n), side(0.0) {
        if (!std::isfinite(s) || s <= 0.0) {
            throw std::invalid_argument( "Side must be finite and > 0.");
        }
        side = s;
        calcArea();

        }

        double getSide() const {
            return side;
        }

        void setSide(double s) {
            if (!std::isfinite(s) || s<= 0.0) {
                throw std::invalid_argument("Side must be finite and >0.");
            }
            //update rectangles base fields directly
            Rectangle::setLength(s);
            Rectangle::setWidth(s);
            side = s;
            calcArea();
        }
        //If someone calls setLength or setWidth on a square
        //(even trhough a  Rectangle* or Rectangle&) , 
        // route it to setSide so all sides match.
        void setLength(double l) override {
            setSide(l);
        }
        void setWidth(double w) override {
            setSide(w) ;
        }
};
#endif
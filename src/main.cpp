#include "BasicShape.h"
#include "Circle.h"
#include "Rectangle.h"
#include "Square.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

// Compare doubles

bool closeEnough(double a, double b, double eps = 1e-9){
    return std::fabs(a - b) < eps;
}

int main() {
    std::cout << std::fixed << std::setprecision(4);

    //build 2 birciles, 2 rectangles, and 1 square
    Circle c1(0.0, 0.0, 3.0, "Circle One");
    Circle c2(1.5, -2.0, 2.5, "Circle Two");
    Rectangle r1(4.0, 5.0, "Rectangle One");
    Rectangle r2(3.0, 7.0);
    Square s1(6.0, "Square One");

    // Store BasicShape* pointers so we get polymorphism without object slicing
    BasicShape* shapes[5] = { &c1, &c2, &r1, &r2, &s1};

    std::cout << "--- Polymorphic calcArea() through BasicShape* ---\n";
    for (int i = 0; i < 5; i++) {
        shapes[i] ->calcArea();
        std::cout << shapes[i]->getName() << " -> Area: " << shapes[i]-> getArea() << "\n";
    }

    // Test Circle setters
    std::cout << " \n--- Circle Setter Tests ---\n";
    double oldArea = c1.getArea();
    c1.setXcenter(5.0);
    c1.setYcenter(5.0);
    std::cout << "After moving center, area unchanged?"
          << (closeEnough(c1.getArea(), oldArea) ? "Yes":"No")
          << " ( " << c1.getArea() << ")\n";

    c1.setRadius(4.0);
    std::cout << "After setting radius to 4.0, new area: " << c1.getArea() << "\n";

    //Test rectangle and square setters (including via Rectangle* and rectangle&)
    std::cout << "\n--- Rectangle and Square Tests ---\n";
    r1.setLength(10.0);
    r1.setWidth(2.0);
    std::cout << "r1 ( 10 x 2) area: " <<r1.getArea() << "\n";
    Rectangle* rectPtr = &s1;
    Rectangle& rectRef = s1;

    rectPtr->setWidth(8.0);
    std::cout << "After rectPtr->setWidth(8.0): side=" << s1.getSide()
              <<", len=" << s1.getLength()
              <<", wid=" << s1.getWidth()
              <<", area=" << s1.getArea() << "\n";

    rectRef.setLength(2.5);
    std::cout << "After rectFef.setLength(2.5): side=" << s1.getSide()
              << ", len" << s1.getLength()
              << ", wid=" << s1.getWidth()
              << ", area=" << s1.getArea() << "\n";

    // Test invalid inputs to make sure bad values are rejected and state stayes the same
    std::cout << "\n--- Invalid Input Tests---\n";
    double savedRadius = c2.getRadius();
    double savedArea = c2.getArea();
    try {
        c2.setRadius(-3.0);
    } catch (const std::invalid_argument& e) {
        std::cout << " Bad radius: " << e.what() << "\n";
        std::cout << "Radius/area still interact? "
                  << (closeEnough(c2.getRadius(), savedRadius) &&
                       closeEnough(c2.getArea(), savedArea) ? "Yes" : "No") << '\n';
        
    }

    try {
        r2.setName("  ");
    } catch (const std::invalid_argument& e) {
        std::cout << " Cought blank name: " << e.what()
                  << " | Name is still: " << r2.getName() << "\n";
    }

    // Small positive boundary test
    Square tiny(0.01, "Tiny Square");
    std::cout << "\nTiny square (side 0.01) area: " << tiny.getArea()
              << " | Matches 0.0001?"
              << (closeEnough(tiny.getArea(), 0.0001, 1e-12) ? "Yes" : "No") << "\n";
    return 0;

}
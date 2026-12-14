#ifndef BASICSHAPE_H
#define BASICSHAPE_H

#include <cmath>
#include <stdexcept>
#include <string>

// shape must have a non empty name and match actual dimension.
class BasicShape {
private:
    double area;
    std::string name;

protected:
//protected outside code can not overwrite it.
    void setArea(double a) {
        if (!std::isfinite(a) || a < 0.0) {
            throw std::invalid_argument("Area must be finite and non-negative.");
        }
        area = a;
    }
// Protected  constructor: only derived classes build a BasicShape.
BasicShape( const std::string& n, double a = 0.0) : area(0.0), name(""){
    setName(n);
    setArea(a);
}
public:
virtual ~BasicShape() {}

    double getArea() const {
        return area;
    }
    std::string getName() const {
        return name;
    }
void setName(const std::string& n) {
    //reject empty or whitespace only names so the object stays valid.
    bool hasChar = false;
    for (size_t i = 0; i < n.length(); i++) {
        if (n[i] != ' ' && n[i] != '\n') {
            hasChar = true;
            break;
        }
    }
    if (n.empty() || !hasChar){
        throw std::invalid_argument(" Name cannot be blank. ");
    }
    name = n;
}
// every shape calculates area differenty
// classes must provide their own version.
    virtual void calcArea() = 0;


};
#endif

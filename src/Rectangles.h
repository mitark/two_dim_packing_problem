#ifndef RECTANGLES_H
#define RECTANGLES_H

#include <vector>

class Rectangle {  //To-do: ei attribuutteja implementation filessa
    public:
        Rectangle(double x, double y, double width, double length);
        std::vector<double> position;
        double area;
        ~Rectangle();
};

#endif
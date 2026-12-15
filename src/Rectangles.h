#ifndef RECTANGLES_H
#define RECTANGLES_H

#include <vector>

class Rectangle {
    public:
        double x1, y1, x2, y2, area;
        Rectangle(double x, double y, double width, double lenght);
};

double footprint(std::vector<Rectangle> rectangles);

#endif
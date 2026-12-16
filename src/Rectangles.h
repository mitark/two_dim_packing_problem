#ifndef RECTANGLES_H
#define RECTANGLES_H

#include <vector>
#include <iostream>

class Rectangle {
    public:
        double x1, y1, x2, y2, width, height, area;
        Rectangle(double x, double y, double width, double height);

        bool operator==(Rectangle compare_rect);
        void show();
};

#endif
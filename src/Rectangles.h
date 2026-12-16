#ifndef RECTANGLES_H
#define RECTANGLES_H // better way to do this exists

#include <vector>

class Rectangle {
    public:
        double x1, y1, x2, y2, width, height, area;
        Rectangle(double x, double y, double width, double height);

        bool operator==(Rectangle compare_rect);
        void show();
};

double footprint(std::vector<Rectangle> rectangles);

bool two_rectangles_overlap(Rectangle rec1, Rectangle rec2);

bool rect_vec_has_overlap(std::vector<Rectangle> rectangles);

Rectangle rotate(Rectangle rec);

Rectangle move(Rectangle rec);

std::pair<Rectangle, Rectangle> swap(Rectangle rec1, Rectangle rec2);

#endif
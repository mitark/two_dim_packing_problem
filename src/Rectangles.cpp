#include "Rectangles.h"

// Define the constructor, Rectangle has attributes x1, y1, x2, y2 and area
Rectangle::Rectangle(double x, double y, double width, double length){
    x1 = x;
    y1 = y;
    x2 = x + width;
    y2 = y + length;
    area = width * length;
}

// Defining function calculating the footprint of the rectangles
double footprint(std::vector<Rectangle> rectangles){
    // If the list is empty, the returned area is 0
    if (rectangles.size() == 0){
        return 0;
    }

    // assign the coordinates of the first rectangle the min and max coordinates for initializing
    double min_x = rectangles[0].x1;
    double max_x = rectangles[0].x2;
    double min_y = rectangles[0].y1;
    double max_y = rectangles[0].y2;

    // Finding the smallest and largest x and y coordinates of all rectangels
    for (auto rec: rectangles) {
        if (rec.x1 < min_x){
            min_x = rec.x1;
        }
        if (rec.x2 > max_x){
            max_x = rec.x2;
        }
        if (rec.y1 < min_y){
            min_y = rec.y1;
        }
        if (rec.y2 > max_y){
            max_y = rec.y2;    
        }
    }

    return (max_x-min_x)*(max_y - min_y);
}

// Define function to check whether two rectangles overlap
bool rectangles_overlap(Rectangle rec1, Rectangle rec2){
    bool x_overlap, y_overlap;

    if ((rec2.x1 > rec1.x1 && rec2.x1 < rec1.x2) || (rec2.x2 > rec1.x1 && rec2.x2 < rec1.x2)){
        x_overlap = true;
    }

    // y coordinates overlap
    if ((rec2.y1 > rec1.y1 && rec2.y1 < rec1.y2) || (rec2.y2 > rec1.y1 && rec2.y2 < rec1.y2)){
        y_overlap = true;
    }

    return x_overlap && y_overlap;
}
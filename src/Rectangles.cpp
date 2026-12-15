#include "Rectangles.h"
#include <iostream>
#include <random>

// The constructor to set values, Rectangle has attributes x1, y1, x2, y2 and area
Rectangle::Rectangle(double x, double y, double width, double height){
    x1 = x;
    y1 = y;
    x2 = x + width;
    y2 = y + height;
    this->width = width;
    this->height = height;
    area = width * height;
}

// A function to show the rectangle
void Rectangle::show(){
    std::cout << "min x: " << x1 << ", max x: " << x2 << ", min y: "<< y1 << ", max y: " << y2 << std::endl;
    std::cout << "width: " << width << ", height: " << height << " and area: " << area << std::endl;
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
    return (max_x - min_x)*(max_y - min_y);
}

// Define function to check whether two rectangles overlap
bool rectangles_overlap(Rectangle rec1, Rectangle rec2){
    bool x_overlap = false, y_overlap = false;

    // x coordinates overlap
    if ((rec2.x1 >= rec1.x1 && rec2.x1 <= rec1.x2) || (rec2.x2 >= rec1.x1 && rec2.x2 <= rec1.x2)){
        x_overlap = true;
    }

    // y coordinates overlap
    if ((rec2.y1 >= rec1.y1 && rec2.y1 <= rec1.y2) || (rec2.y2 >= rec1.y1 && rec2.y2 <= rec1.y2)){
        y_overlap = true;
    }

    return x_overlap && y_overlap;
}

// Function to rotate a rectangle +- 90 deg by the middle; returns the rotated rectangle
Rectangle rotate(Rectangle rec){
    // Calculating the coordinates of the middle point of the rectangle and width and height
    double x_middle = (rec.x1 + rec.x2)/2.0;
    double y_middle = (rec.y1 + rec.y2)/2.0;

    // new coordinates of the first corner
    double new_x1 = x_middle - rec.height/2.0;
    double new_y1 = y_middle - rec.width/2.0;

    return Rectangle(new_x1, new_y1, rec.height, rec.width);
}

// Function to move a rectangle into a random direction
Rectangle move(Rectangle rec){
    // Both deltax and deltay are give a random value in range [-1,1)

    std::random_device rd;  // a seed source for the random number engine
    std::mt19937 gen(rd()); // mersenne_twister_engine seeded with rd()
    std::uniform_real_distribution<> dis(-1.0, 1.0);

    double deltax = dis(gen);
    double deltay = dis(gen);

    return Rectangle(rec.x1 + deltax, rec.y1 + deltay, rec.width, rec.height);
}
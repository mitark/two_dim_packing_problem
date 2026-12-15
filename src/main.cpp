#include <iostream>
#include <random>
#include "Rectangles.h"

int main() {
    std::mt19937_64 generator;
    std::cout << "Hello World\n";

    Rectangle rec1 = Rectangle(1.0, 1.0, 2.0, 2.0);
    Rectangle rec2 = Rectangle(-2.0, 4.0, 2.0, 1.0);
    Rectangle rec3 = Rectangle(3.0, 0.0, 2.0, 2.0);
    Rectangle rec4 = Rectangle(1.0, 2.0, 1.0, 1.0); // overlaps with rec1

    std::cout << "Rectangle 1: \n" << "min x: " << rec1.x1 << "\nmax x: " << rec1.x2 << "\nmin y: "<< rec1.y1 << "\nmax y: " << rec1.y2 << std::endl;
    std::cout << "Area of rect1: " << rec1.area << "\n";
    
    double fp = footprint(std::vector{rec1, rec2, rec3});

    std::cout << "Footprint of rect1, rect2, rect3: " << fp << std::endl;

    std::cout << "Do the rectangles rec1 and rec2 overlap: " << rectangles_overlap(rec1, rec4) << std::endl;

    return 0;
}
#include <iostream>
#include <random>
#include "Rectangles.h"

int main() {
    std::mt19937_64 generator;
    std::cout << "Hello World\n";

    Rectangle rect1 = Rectangle(1.0, 1.0, 2.0, 2.0);
    Rectangle rect2 = Rectangle(-2.0, 4.0, 2.0, 1.0);
    Rectangle rect3 = Rectangle(3.0, 0.0, 2.0, 2.0);

    std::cout << "Rectangle 1: \n" << "min x: " << rect1.x1 << "\nmax x: " << rect1.x2 << "\nmin y: "<< rect1.y1 << "\nmax y: " << rect1.y2 << std::endl;
    std::cout << "Area of rect1: " << rect1.area << "\n";
    
    double fp = footprint(std::vector{rect1, rect2, rect3});

    std::cout << "Footprint of rect1, rect2, rect3: " << fp << std::endl;

    return 0;
}
#include <iostream>
#include <random>
#include "Rectangles.h"

int main() {
    std::mt19937_64 generator;
    std::cout << "Hello World\n";

    // Making a few rectangles
    Rectangle rec1 = Rectangle(1.0, 1.0, 2.0, 2.0);
    Rectangle rec2 = Rectangle(-2.0, 4.0, 2.0, 1.0);
    Rectangle rec3 = Rectangle(3.0, 0.0, 2.0, 2.0);
    Rectangle rec4 = Rectangle(1.0, 2.0, 2.0, 1.0); // this overlaps with rec1

    std::cout << "Rectangle 1:\n";
    rec1.show();

    double fp = footprint(std::vector{rec1, rec2, rec3});

    std::cout << "\nFootprint of rect1, rect2, rect3: " << fp << std::endl;
    std::cout << "Do the rectangles rec1 and rec2 overlap: " << rectangles_overlap(rec1, rec2) << std::endl;
    std::cout << "Do the rectangles rec1 and rec4 overlap: " << rectangles_overlap(rec1, rec4) << std::endl;

    // testing rotation, rec5 is the rectangle created when rotating rec4
    Rectangle rec5 = rotate(rec4);

    std::cout << "\nRectangle 4:\n"; rec4.show();
    std::cout << "\nRectangle 5, i.e. rotated rectangle 4:\n"; rec5.show();

    // moving rec5, rec6 is the rectangle created when movin rec5
    Rectangle rec6 = move(rec5);
    std::cout << "\nRectangle 6, i.e. moved rectangle 5:\n"; rec6.show();

    return 0;
}
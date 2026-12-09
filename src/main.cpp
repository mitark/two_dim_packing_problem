#include <iostream>
#include <random>
#include "Rectangles.h"

int main() {
    std::mt19937_64 generator;
    std::cout << "Hello World\n";

    Rectangle rect = Rectangle(1.0, 1.0, 1.0, 2.0, 2.0);

    std::cout << rect.area << "\n";
    
    return 0;
}
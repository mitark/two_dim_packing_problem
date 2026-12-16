#include <iostream>
#include <iomanip>
#include <random>
#include "Rectangles.h"

int main() {
    std::cout << std::setprecision(10);

    std::random_device rd;
    std::mt19937_64 generator(rd());
    std::uniform_real_distribution<double> dist_size(0., 2.);
    std::uniform_real_distribution<double> dist_pos(0., 18.);

    std::vector<Rectangle> rects;

    while (rects.size() < 10) {
        // Generate the size and position of the rectangle by random
        auto x = dist_pos(generator);
        auto y = dist_pos(generator);
        auto width = dist_size(generator);
        auto height = dist_size(generator);

        Rectangle rect = Rectangle(x, y, width, height);

        bool overlaps_with_others = false;
        for (auto item : rects) {
            if (rectangles_overlap(rect, item)) overlaps_with_others = true;
        }

        // Only add this rect to the vector of rectangles if it does not overlap with others in the vector
        if (!overlaps_with_others) {
            rects.push_back(rect);
        }
        
    }
    
    // Print footprint

    std::cout << "Footprint of the rects vector: " << footprint(rects) << "\n";

    for (auto rec : rects) {
        rec.show();
    }

    // Making a few rectangles
    Rectangle rec1 = Rectangle(1.0, 1.0, 2.0, 1.0);
    Rectangle rec2 = Rectangle(-2.0, 4.0, 2.0, 1.0);
    Rectangle rec3 = Rectangle(4.0, 0.0, 1.0, 2.0);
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
    Rectangle rec6 = move(rec4);
    std::cout << "\nRectangle 6, i.e. moved rectangle 4:\n"; rec6.show();

    // swapping the places of rec1 and rec3; rec7 and rec8 are rec1 and rec4 in their swapped places
    auto rectangles = swap(rec1, rec3);
    auto[rec7, rec8] = rectangles; // unpacking the pair

    std::cout << "\nRectangle 1 before swapping:\n"; rec1.show();
    std::cout << "\nRectangle 3 before swapping:\n"; rec3.show();

    std::cout << "\nRectangle 1 after swapping:\n"; rec7.show();
    std::cout << "\nRectangle 3 after swapping:\n"; rec8.show();


    return 0;
}
#include <iostream>
#include <iomanip>
#include <random>
#include <string>
#include "Rectangles.h"

int main() {
    std::cout << std::setprecision(10);

    std::random_device rd;
    std::mt19937_64 generator(rd());

    int rect_vec_length = 10;
    double rect_max_size = 2.;

    std::uniform_real_distribution<double> dist_size(0., rect_max_size);
    std::uniform_real_distribution<double> dist_pos(0., rect_max_size * (rect_vec_length - 1));

    std::uniform_int_distribution<int> choose_operation_dist(1, 3);
    std::uniform_int_distribution<int> choose_rect_dist(0, rect_vec_length - 1); // Get random index in the range of rects vector
    
    std::vector<Rectangle> rects;

    while (rects.size() < rect_vec_length) {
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

    int n_calculations = 10;
    double fp = footprint(rects);

    std::cout << "Before operations the footprint is " << fp << "\n\n";

    for (int i = 1; i <= n_calculations; i++) {
        int operation_num = choose_operation_dist(generator);
        int rect_num = choose_rect_dist(generator);
        std::string operation;

        if (operation_num == 1) {
            operation = "move";
            std::cout << "Moving rectangle" << rect_num << " position (" << rects[rect_num].x1 << ", " << rects[rect_num].y1 << ")\n"; 
            
            auto new_rect = move(rects[rect_num]);

            bool overlaps_with_others = false;

            for (Rectangle item : rects) {
                if (item == rects[rect_num]) continue;
                if (rectangles_overlap(item, new_rect)) overlaps_with_others = true;
            }

            if (!overlaps_with_others) rects[rect_num] = new_rect;

            std::cout << "After moving the pos is (" << rects[rect_num].x1 << ", " << rects[rect_num].y1 << ")\n";
        } else if (operation_num == 2) {
            operation = "rotate";
            std::cout << "Rotating rectangle" << rect_num << " position (" << rects[rect_num].x1 << ", " << rects[rect_num].y1 << ")\n"; 

            auto new_rect = rotate(rects[rect_num]);

            bool overlaps_with_others = false;

            for (Rectangle item : rects) {
                if (item == rects[rect_num]) continue;
                if (rectangles_overlap(item, new_rect)) overlaps_with_others = true;
            }

            if (!overlaps_with_others) rects[rect_num] = new_rect;

            std::cout << "After rotating the pos is (" << rects[rect_num].x1 << ", " << rects[rect_num].y1 << ")\n";
        } else {
            operation = "swap";
            
            // Decide which rect to swap with but do not accept with itself
            int swap_num = rect_num;
            while (swap_num == rect_num) swap_num = choose_rect_dist(generator);
            std::cout << "Swapping (" << rects[rect_num].x1 << ", " << rects[rect_num].y1 << ")\n";
            std::cout << "with rect (" << rects[swap_num].x1 << ", " << rects[swap_num].y1 << ")\n";
            
            auto new_rects = swap(rects[rect_num], rects[swap_num]);

            auto candidate1 = std::get<0>(new_rects);
            auto candidate2 = std::get<1> (new_rects);

            bool overlaps_with_others = false;

            for (Rectangle item : rects) {
                if (item == rects[rect_num] || item == rects[swap_num]) continue;
                if (rectangles_overlap(item, candidate1) || rectangles_overlap(item, candidate2)) overlaps_with_others = true;
            }

            if (!overlaps_with_others) {
                rects[rect_num] = std::get<0>(new_rects);
                rects[swap_num] = std::get<1>(new_rects);
            }

            std::cout << "After swapping the pos is (" << rects[rect_num].x1 << ", " << rects[rect_num].y1 << ")\n";
            std::cout << "And for the swapped rect (" << rects[swap_num].x1 << ", " << rects[swap_num].y1 << ")\n";

        }
        
        fp = footprint(rects);
        std::cout << "After operation number " << i << " (" << operation << ") the footprint is " << fp << "\n\n";
    }


    // Testing area

    /*
    // Making a few rectangles
    Rectangle rec1 = Rectangle(1.0, 1.0, 2.0, 1.0);
    Rectangle rec2 = Rectangle(-2.0, 4.0, 2.0, 1.0);
    Rectangle rec3 = Rectangle(4.0, 0.0, 1.0, 2.0);
    Rectangle rec4 = Rectangle(1.0, 2.0, 2.0, 1.0); // this overlaps with rec1

    std::cout << "Rectangle 1:\n";
    rec1.show();

    fp = footprint(std::vector{rec1, rec2, rec3});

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

    // swapping the places of rec1 and rec3; rec7 and rec8 are rec1 and rec3 in their swapped places
    auto rectangles = swap(rec1, rec3);
    auto[rec7, rec8] = rectangles; // unpacking the pair

    std::cout << "\nRectangle 1 before swapping:\n"; rec1.show();
    std::cout << "\nRectangle 3 before swapping:\n"; rec3.show();

    std::cout << "\nRectangle 1 after swapping:\n"; rec7.show();
    std::cout << "\nRectangle 3 after swapping:\n"; rec8.show();

    */

    return 0;
}
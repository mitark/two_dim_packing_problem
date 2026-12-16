#include <iostream>
#include <iomanip>
#include <random>
#include <string>
#include <cmath>
#include "Rectangles.h"

int main() {
    std::cout << std::setprecision(10);

    std::random_device rd;
    std::mt19937_64 generator(rd());

    int rect_vec_length = 10;
    double rect_max_size = 2.;
    double c = 0.1;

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
            if (two_rectangles_overlap(rect, item)) overlaps_with_others = true;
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
        std::vector<Rectangle> new_rects = rects; // Create a vector that will change with operation, this is compared to original rects
        std::string operation;

        if (operation_num == 1) {
            operation = "move";
            std::cout << "Moving rectangle" << rect_num << "position (" << new_rects[rect_num].x1 << ", " << new_rects[rect_num].y1 << ")\n"; 
            
            auto moved_rect = move(new_rects[rect_num]);

            bool overlaps_with_others = false;


            for (Rectangle item : new_rects) {
                if (item == new_rects[rect_num]) continue;
                if (two_rectangles_overlap(item, moved_rect)) overlaps_with_others = true;
            }

            if (!overlaps_with_others) new_rects[rect_num] = moved_rect;
            else std::cout << "Forbidden, overlaps\n";

            std::cout << "After moving the pos is (" << new_rects[rect_num].x1 << ", " << new_rects[rect_num].y1 << ")\n";
        } else if (operation_num == 2) {
            operation = "rotate";
            std::cout << "Rotating rectangle" << rect_num << " position (" << new_rects[rect_num].x1 << ", " << new_rects[rect_num].y1 << ")\n"; 

            auto rotated_rect = rotate(new_rects[rect_num]);

            bool overlaps_with_others = false;

            for (Rectangle item : new_rects) {
                if (item == new_rects[rect_num]) continue;
                if (two_rectangles_overlap(item, rotated_rect)) overlaps_with_others = true;
            }

            if (!overlaps_with_others) new_rects[rect_num] = rotated_rect;
            else std::cout << "Forbidden, overlaps\n";

            std::cout << "After rotating the pos is (" << new_rects[rect_num].x1 << ", " << new_rects[rect_num].y1 << ")\n";
        } else {
            operation = "swap";
            
            // Decide which rect to swap with but do not accept with itself
            int swap_num = rect_num;
            while (swap_num == rect_num) swap_num = choose_rect_dist(generator);
            std::cout << "Swapping (" << new_rects[rect_num].x1 << ", " << new_rects[rect_num].y1 << ")\n";
            std::cout << "with rect (" << new_rects[swap_num].x1 << ", " << new_rects[swap_num].y1 << ")\n";
            
            auto swapped_rects = swap(new_rects[rect_num], new_rects[swap_num]);

            auto candidate1 = std::get<0>(swapped_rects);
            auto candidate2 = std::get<1> (swapped_rects);

            bool overlaps_with_others = false;

            for (Rectangle item : new_rects) {
                if (item == new_rects[rect_num] || item == new_rects[swap_num]) continue;
                if (two_rectangles_overlap(item, candidate1) || two_rectangles_overlap(item, candidate2)) overlaps_with_others = true;
            }

            if (!overlaps_with_others) {
                new_rects[rect_num] = std::get<0>(swapped_rects);
                new_rects[swap_num] = std::get<1>(swapped_rects);
            } else std::cout << "Forbidden, overlaps\n";

            //std::cout << "After swapping the pos is (" << new_rects[rect_num].x1 << ", " << new_rects[rect_num].y1 << ")\n";
            //std::cout << "And for the swapped rect (" << new_rects[swap_num].x1 << ", " << new_rects[swap_num].y1 << ")\n";

        }
        
        fp = footprint(new_rects);
        std::cout << "After operation number " << i << " (" << operation << ") the footprint is " << fp << "\n\n";
        double deltafp = footprint(new_rects) - footprint(rects);
        
        std::uniform_real_distribution<double> dist_xi(0., 1.);

        double xi = dist_xi(generator);

        if (xi < std::exp(-deltafp/c)) {
            std::cout << "Selecting the new x\n";
            rects = new_rects;
        }
    }

    return 0;
}
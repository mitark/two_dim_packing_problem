#include <iomanip>
#include <string>
#include <limits>
#include <cmath>
#include "Rectangles.h"
#include "Helperfunctions.h"

int main() {
    std::cout << std::setprecision(10);

    // Initializing variables
    double rect_min_size = 1.;
    double rect_max_size = 10.;
    int n_calculations = 10000;
    std::vector<double> fps; // For footprints

    // Prompting params from the user
    int amount_of_rects = prompt_valid_input("amount of rectangles", std::pair(5,500));
    double c = prompt_valid_input("c", std::pair(0., std::numeric_limits<double>::infinity()));
    double c_min = prompt_valid_input("c_min", std::pair(0., c));
    double alpha = prompt_valid_input("alpha", std::pair(0.,1.));

    // Creating initial config of rectangles
    std::vector<Rectangle> rects = generate_rect_collection(amount_of_rects, rect_min_size, rect_max_size);
    write_rects_to_file("../run/init_config.dat", rects);

    // Creating a generator and distributions to choose a random operator and a random rectangle
    std::random_device rd;
    std::mt19937_64 generator(rd());
    std::uniform_int_distribution<int> choose_operation_dist(1, 3);
    std::uniform_int_distribution<int> choose_rect_dist(0, amount_of_rects - 1); // Get random index in the range of rects vector
   
    // Initial footprint
    double init_fp = footprint(rects);
    fps.push_back(init_fp);
    std::cout << "Before operations the footprint is " << init_fp << "\n\n";

    // Running SA algorithm
    while (c >= c_min) {
        for (int i = 1; i <= n_calculations; i++) {
            int operation_num = choose_operation_dist(generator);
            std::vector<Rectangle> new_rects; // Create a vector that will change with operation, this is compared to original rects
            std::string operation;

            if (operation_num == 1) {
                new_rects = apply_move(rects);
            } else if (operation_num == 2) {
                new_rects = apply_rotate(rects);
            } else {
                new_rects = apply_swap(rects);
            }

            rects = compare_with_xi(new_rects, rects, c); // apply the xi condition and return either modified or original rect to the rects vector

            fps.push_back(footprint(rects));
        }

        c = alpha * c;
    }

    write_rects_to_file("../run/final_config.dat", rects);
    write_footprints_to_file("../run/footprints.dat", fps);

    double final_fp = footprint(rects);
    std::cout << "Footprint after iterations " << final_fp << "\n";
    
    return 0;
}
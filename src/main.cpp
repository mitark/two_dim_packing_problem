#include <iomanip>
#include <chrono>
#include <format>
#include <string>
#include <limits>
#include <cmath>
#include "Rectangles.h"
#include "Helperfunctions.h"

int main() {
    std::cout << std::setprecision(10);

    std::random_device rd;
    std::mt19937_64 generator(rd());

    int amount_of_rects = 10;
    double rect_max_size = 7.;
    double c_min = 0.0001;
    double c = prompt_valid_input("c", std::pair(0., std::numeric_limits<double>::infinity()));
    double alpha = prompt_valid_input("alpha", std::pair(0.,1.));

    std::vector<double> fps;

    std::vector<Rectangle> rects = generate_rect_collection(amount_of_rects, rect_max_size);

    write_rects_to_file("../run/init_config.dat", rects);
    
    std::uniform_int_distribution<int> choose_operation_dist(1, 3);
    std::uniform_int_distribution<int> choose_rect_dist(0, amount_of_rects - 1); // Get random index in the range of rects vector

    int n_calculations = 1000;

    double init_fp = footprint(rects);
    fps.push_back(init_fp);

    std::cout << "Before operations the footprint is " << init_fp << "\n\n";

    while (c >= c_min) {
        for (int i = 1; i <= n_calculations; i++) {
        int operation_num = choose_operation_dist(generator);
        std::vector<Rectangle> new_rects; // Create a vector that will change with operation, this is compared to original rects
        std::string operation;

        if (operation_num == 1) {
            operation = "move";
            new_rects = apply_move(rects);
        } else if (operation_num == 2) {
            operation = "rotate";
            new_rects = apply_rotate(rects);
        } else {
            operation = "swap";
            new_rects = apply_swap(rects);
        }

        rects = compare_with_xi(new_rects, rects, c); // apply the xi condition and return either modified or original rect to the rects vector

        //std::cout << "Footprint at operation " << i << " (" << operation << "):" << footprint(rects) << "\n";

        fps.push_back(footprint(rects));

        // Saving intermediate results, for debugging
        //std::string c_round = std::to_string(c);
        //std::string filename = "../run/mid_config_" + c_round + ".dat";
        //write_rects_to_file(filename, rects);
        }

        c = alpha * c;
    }

    write_rects_to_file("../run/final_config.dat", rects);
    write_footprints_to_file("../run/footprints.dat", fps);

    double final_fp = footprint(rects);
    std::cout << "Footprint after iterations " << final_fp << "\n";
    
    return 0;
}
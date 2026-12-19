#include "Helperfunctions.h"

// Function to calculate the total area of the rectangles
double footprint(std::vector<Rectangle> rects){
    // If the list is empty, the returned area is 0
    if (rects.size() == 0){
        return 0;
    }

    // Assign the coordinates of the first rectangle the min and max coordinates for initializing
    double min_x = rects[0].x1;
    double max_x = rects[0].x2;
    double min_y = rects[0].y1;
    double max_y = rects[0].y2;

    // Finding the smallest and largest x and y coordinates of all rectangels
    for (auto rect: rects) {
        if (rect.x1 < min_x){
            min_x = rect.x1;
        }
        if (rect.x2 > max_x){
            max_x = rect.x2;
        }
        if (rect.y1 < min_y){
            min_y = rect.y1;
        }
        if (rect.y2 > max_y){
            max_y = rect.y2;    
        }
    }
    return (max_x - min_x)*(max_y - min_y);
}

bool two_rectangles_overlap(Rectangle rect1, Rectangle rect2){
    bool x_overlap = false, y_overlap = false;

    // x coordinates overlap
    if (rect2.x1 <= rect1.x2 && rect1.x1 <= rect2.x2) {
        x_overlap = true;
    }

    // y coordinates overlap
    if (rect2.y1 <= rect1.y2 && rect1.y1 <= rect2.y2){
        y_overlap = true;
    }

    return x_overlap && y_overlap;
}

// Checks whether the examined rectangle overlaps with any of the rectangles in the given vector
bool overlaps_with_others(std::vector<Rectangle> rects, int compare_rect_index, Rectangle compare_rect) {
    for (Rectangle rect : rects) {
                if (rect == rects[compare_rect_index]) continue; // The rectangle always overlaps with itself
                if (two_rectangles_overlap(rect, compare_rect)) return true;
            }
    return false;
}

// Function to rotate a rectangle +- 90 deg from the middle point. Returns the rotated rectangle.
Rectangle rotate(Rectangle rect){
    // Calculating middle points
    double x_middle = (rect.x1 + rect.x2)/2.0;
    double y_middle = (rect.y1 + rect.y2)/2.0;

    // New coordinates of the first corner
    double new_x1 = x_middle - rect.height/2.0;
    double new_y1 = y_middle - rect.width/2.0;

    return Rectangle(new_x1, new_y1, rect.height, rect.width);
}

// Function to apply the rotate function to a randomly chosen rectangle
// Returns the rectangle vector with the rotated rectangle in case of no overlap and the original vector in case of overlap as the operation is rejected
std::vector<Rectangle> apply_rotate(std::vector<Rectangle> rects) {
    auto[chosen_rect, rect_num] = choose_random_rect(rects);

    Rectangle rotated_rect = rotate(chosen_rect);
    
    std::vector<Rectangle> edited_rects = rects;
    edited_rects[rect_num] = rotated_rect;
    
    if (!overlaps_with_others(rects, rect_num, rotated_rect)) return edited_rects;
    else return rects;
}

// Function to move a rectangle into a random direction, where both deltax and deltay are given a random value in range [-5,5). Returns the moved rectangle.
Rectangle move(Rectangle rect){
    std::random_device rd;  // a seed source for the random number engine
    std::mt19937 gen(rd()); // mersenne_twister_engine seeded with rd()
    std::uniform_real_distribution<> dis(-5.0, 5.0); 

    double deltax = dis(gen);
    double deltay = dis(gen);

    return Rectangle(rect.x1 + deltax, rect.y1 + deltay, rect.width, rect.height);
}

// Function to apply the move function to a randomly chosen rectangle
// Returns the rectangle vector with the moved rectangle in case of no overlap and the original vector in case of overlap as the operation is rejected
std::vector<Rectangle> apply_move(std::vector<Rectangle> rects) {
    // Pick which rectangle to move
    auto[chosen_rect, rect_num] = choose_random_rect(rects);

    auto moved_rect = move(chosen_rect);

    std::vector<Rectangle> edited_rects = rects;
    edited_rects[rect_num] = moved_rect;

    if (!overlaps_with_others(rects, rect_num, moved_rect)) {
        return edited_rects;
    }
    else return rects;
}

// Function to swap the positions of two rectangles from their middle points. Returns the swapped rectangles.
std::pair<Rectangle,Rectangle> swap(Rectangle rect1, Rectangle rect2){
    double rect1_x_middle = (rect1.x1 + rect1.x2)/2.0;
    double rect2_x_middle = (rect2.x1 + rect2.x2)/2.0;
    double rect1_y_middle = (rect1.y1 + rect1.y2)/2.0;
    double rect2_y_middle = (rect2.y1 + rect2.y2)/2.0;

    double new_rect1_x1 = rect2_x_middle - rect1.width/2.0;
    double new_rect1_y1 = rect2_y_middle - rect1.height/2.0;
    double new_rect2_x1 = rect1_x_middle - rect2.width/2.0;
    double new_rect2_y1 = rect1_y_middle - rect2.height/2.0;

    Rectangle new_rect1 = Rectangle(new_rect1_x1, new_rect1_y1, rect1.width, rect1.height);
    Rectangle new_rect2 = Rectangle(new_rect2_x1, new_rect2_y1, rect2.width, rect2.height);

    return std::pair{new_rect1, new_rect2};
}

// Function to apply the swap function to two randomly chosen rectangles
// Returns the rectangle vector with the swapped rectangles in case of no overlap and the original vector in case of overlap as the operation is rejected
std::vector<Rectangle> apply_swap(std::vector<Rectangle> rects) {
    auto[chosen_rect, rect_num] = choose_random_rect(rects);
    auto other_rect = chosen_rect;
    int other_num;

    // Makes sure that the two different rectangles are chosen
    while (other_rect == chosen_rect) {
        auto other_choice = choose_random_rect(rects);
        other_rect = std::get<0>(other_choice);
        other_num = std::get<1>(other_choice);
    }

    auto[rect1, rect2] = swap(chosen_rect, other_rect);

    std::vector<Rectangle> edited_rects = rects;
    edited_rects[rect_num] = rect1;
    edited_rects[other_num] = rect2;

    if (!(overlaps_with_others(rects, rect_num, rect1) || overlaps_with_others(rects, other_num, rect2))) {
        return edited_rects;
    }
    else return rects;
}

// Generates a random number xi in the interval [0,1) to accept the new rectangle configuration with a some probability
// Returns the new rectangles vector in case of appropriate change in the footprint, and otherwise the old retangles vector
std::vector<Rectangle> compare_with_xi(std::vector<Rectangle> new_rects, std::vector<Rectangle> rects, double c) {
    std::random_device rd;
    std::mt19937_64 generator(rd());

    std::uniform_real_distribution<> dist_xi(0., 1.);
    double xi = dist_xi(generator);

    double deltafp = footprint(new_rects) - footprint(rects);

    if (xi < std::exp(-deltafp/c)) return new_rects;
    else return rects;
}

// Chooses a random rectangle from the given vector and returns the Rectangle object and its index
std::pair<Rectangle,int> choose_random_rect(std::vector<Rectangle> rects) {
    std::random_device rd;  // a seed source for the random number engine
    std::mt19937 gen(rd()); // mersenne_twister_engine seeded with rd()
    std::uniform_int_distribution<> dist_rect_index(0, rects.size() - 1);

    int rect_index = dist_rect_index(gen);
    Rectangle chosen_rect = rects[rect_index];
    
    return std::pair{chosen_rect, rect_index};
}

// Generate a certain amount of Rectangles with random but appropriate position and size in a certain area.
std::vector<Rectangle> generate_rect_collection(int vec_length, double min_size, double max_size) {
    std::random_device rd;
    std::mt19937_64 generator(rd());
    
    std::uniform_real_distribution<double> dist_size(min_size, max_size);
    std::uniform_real_distribution<double> dist_pos(0., max_size * (std::sqrt(vec_length)));

    std::vector<Rectangle> rects;
    while (rects.size() < vec_length) {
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
    return rects;
}

// Writes the coordinates of the lower left corner and width and height of each rectangle in the vector to file
void write_rects_to_file(std::string fname, std::vector<Rectangle> rects){
    std::ofstream myFile(fname); 

    for (Rectangle rect : rects) {
        myFile << rect.x1 << "," << rect.y1 << "," << rect.width << "," << rect.height << "\n";
    }

    myFile.close(); 
}

// Writes the values of the vector to a file
void write_footprints_to_file(std::string fname, std::vector<double> footprints){
    std::ofstream myFile(fname); 

    for (double fp : footprints) {
        myFile << fp << "\n";
    }

    myFile.close(); 
}

// Prompts a parameter value from the user until a valid number input in the determined interval is given
double prompt_valid_input(std::string param_name, std::pair<double, double> interval){
    std::string input;
    double param_val;
    bool valid_val = false;

    auto [lower_limit, upper_limit] = interval;

    while (!valid_val){
        std::cout << "Give a value for parameter " << param_name << ": " ;
        std::cin >> input;

        try {
            param_val = std::stod(input);
            if (param_val > lower_limit && param_val < upper_limit){
                valid_val=true;
            }
            else throw std::invalid_argument("");

        } catch (std::invalid_argument& e) {
            std::cout << "Invalid argument, " << param_name << " must be a number between " << lower_limit << " and " << upper_limit << std::endl;
        }   
    }
    return param_val;
}
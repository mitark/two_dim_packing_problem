#include "Helperfunctions.h"

// Defining function calculating the footprint of the rectangles
double footprint(std::vector<Rectangle> rectangles){
    // If the list is empty, the returned area is 0
    if (rectangles.size() == 0){
        return 0;
    }

    // assign the coordinates of the first rectangle the min and max coordinates for initializing
    double min_x = rectangles[0].x1;
    double max_x = rectangles[0].x2;
    double min_y = rectangles[0].y1;
    double max_y = rectangles[0].y2;

    // Finding the smallest and largest x and y coordinates of all rectangels
    for (auto rec: rectangles) {
        if (rec.x1 < min_x){
            min_x = rec.x1;
        }
        if (rec.x2 > max_x){
            max_x = rec.x2;
        }
        if (rec.y1 < min_y){
            min_y = rec.y1;
        }
        if (rec.y2 > max_y){
            max_y = rec.y2;    
        }
    }
    return (max_x - min_x)*(max_y - min_y);
}

bool two_rectangles_overlap(Rectangle rec1, Rectangle rec2){
    bool x_overlap = false, y_overlap = false;

    // x coordinates overlap
    if (rec2.x1 <= rec1.x2 && rec1.x1 <= rec2.x2) {
        x_overlap = true;
    }

    // y coordinates overlap
    if (rec2.y1 <= rec1.y2 && rec1.y1 <= rec2.y2){
        y_overlap = true;
    }

    return x_overlap && y_overlap;
}

bool overlaps_with_others(std::vector<Rectangle> rectangles, int index, Rectangle compare_rect) {
    for (Rectangle item : rectangles) {
                if (item == rectangles[index]) continue;
                if (two_rectangles_overlap(item, compare_rect)) return true;
            }
    return false;
}


// Function to rotate a rectangle +- 90 deg by the middle; returns the rotated rectangle
Rectangle rotate(Rectangle rec){
    // Calculating the coordinates of the middle point of the rectangle and width and height
    double x_middle = (rec.x1 + rec.x2)/2.0;
    double y_middle = (rec.y1 + rec.y2)/2.0;

    // new coordinates of the first corner
    double new_x1 = x_middle - rec.height/2.0;
    double new_y1 = y_middle - rec.width/2.0;

    return Rectangle(new_x1, new_y1, rec.height, rec.width);
}

std::vector<Rectangle> apply_rotate(std::vector<Rectangle> rectangles) {
    auto[chosen_rect, rect_num] = choose_random_rect(rectangles);

    Rectangle rotated_rect = rotate(chosen_rect);
    
    std::vector<Rectangle> edited_rects = rectangles;
    edited_rects[rect_num] = rotated_rect;
    
    if (!overlaps_with_others(rectangles, rect_num, rotated_rect)) return edited_rects;
    else return rectangles;
}

// Function to move a rectangle into a random direction
Rectangle move(Rectangle rec){
    // Both deltax and deltay are given a random value in range [-1,1)

    std::random_device rd;  // a seed source for the random number engine
    std::mt19937 gen(rd()); // mersenne_twister_engine seeded with rd()
    std::uniform_real_distribution<> dis(-5.0, 5.0); 

    double deltax = dis(gen);
    double deltay = dis(gen);

    return Rectangle(rec.x1 + deltax, rec.y1 + deltay, rec.width, rec.height);
}


std::vector<Rectangle> apply_move(std::vector<Rectangle> rectangles) {
    // Pick which rectangle to move
    auto[chosen_rect, rect_num] = choose_random_rect(rectangles);

    auto moved_rect = move(chosen_rect);

    std::vector<Rectangle> edited_rects = rectangles;
    edited_rects[rect_num] = moved_rect;

    if (!overlaps_with_others(rectangles, rect_num, moved_rect)) {
        return edited_rects;
    }
    else return rectangles;
}

// Function to swap the positions of two rectangles
std::pair<Rectangle,Rectangle> swap(Rectangle r1, Rectangle r2){
    double r1_x_middle = (r1.x1 + r1.x2)/2.0;
    double r2_x_middle = (r2.x1 + r2.x2)/2.0;
    double r1_y_middle = (r1.y1 + r1.y2)/2.0;
    double r2_y_middle = (r2.y1 + r2.y2)/2.0;

    double new_r1_x1 = r2_x_middle - r1.width/2.0;
    double new_r1_y1 = r2_y_middle - r1.height/2.0;
    double new_r2_x1 = r1_x_middle - r2.width/2.0;
    double new_r2_y1 = r1_y_middle - r2.height/2.0;

    Rectangle new_r1 = Rectangle(new_r1_x1, new_r1_y1, r1.width, r1.height);
    Rectangle new_r2 = Rectangle(new_r2_x1, new_r2_y1, r2.width, r2.height);

    return std::pair{new_r1, new_r2};
}

std::vector<Rectangle> apply_swap(std::vector<Rectangle> rectangles) {
    auto[chosen_rect, rect_num] = choose_random_rect(rectangles);
    auto other_rect = chosen_rect;
    int other_num;
    while (other_rect == chosen_rect) {
        auto other_choice = choose_random_rect(rectangles);
        other_rect = std::get<0>(other_choice);
        other_num = std::get<1>(other_choice);
    }

    auto[r1, r2] = swap(chosen_rect, other_rect);

    std::vector<Rectangle> edited_rects = rectangles;
    edited_rects[rect_num] = r1;
    edited_rects[other_num] = r2;

    if (!(overlaps_with_others(rectangles, rect_num, r1) || overlaps_with_others(rectangles, other_num, r2))) {
        return edited_rects;
    }
    else return rectangles;
}

std::vector<Rectangle> compare_with_xi(std::vector<Rectangle> new_rects, std::vector<Rectangle> rects, double c) {
    std::random_device rd;
    std::mt19937_64 generator(rd());

    std::uniform_real_distribution<> dist_xi(0., 1.);
    double xi = dist_xi(generator);

    double deltafp = footprint(new_rects) - footprint(rects);

    if (xi < std::exp(-deltafp/c)) return new_rects;
    else return rects;
}

std::pair<Rectangle,int> choose_random_rect(std::vector<Rectangle> rectangles) {
    std::random_device rd;  // a seed source for the random number engine
    std::mt19937 gen(rd()); // mersenne_twister_engine seeded with rd()
    std::uniform_int_distribution<> dist_rect_index(0, rectangles.size() - 1);

    int rect_index = dist_rect_index(gen);
    Rectangle chosen_rect = rectangles[rect_index];
    
    return std::pair{chosen_rect, rect_index};
}

std::vector<Rectangle> generate_rect_collection(int vec_length, double min_size, double max_size) {
    std::random_device rd;
    std::mt19937_64 generator(rd());
    
    std::uniform_real_distribution<double> dist_size(min_size, max_size); // try not to make too small rectangles to the initial config
    std::uniform_real_distribution<double> dist_pos(0., max_size * (vec_length - 1));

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

void write_rects_to_file(std::string fname, std::vector<Rectangle> rectangles){
    std::ofstream myFile(fname); 

    for (Rectangle item : rectangles) {
        myFile << item.x1 << "," << item.y1 << "," << item.width << "," << item.height << "\n";
    }

    myFile.close(); 
}

void write_footprints_to_file(std::string fname, std::vector<double> footprints){
    std::ofstream myFile(fname); 

    for (double fp : footprints) {
        myFile << fp << "\n";
    }

    myFile.close(); 
}

double prompt_valid_input(std::string param_name, std::pair<double, double> interval){
    std::string input;
    double param_val;
    bool valid_val = false;

    auto [lower_limit, upper_limit] = interval;

    while (!valid_val){
        std::cout << "Give an initial value for parameter " << param_name << ": " ;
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
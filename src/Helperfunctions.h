#ifndef HELPERFUNCTIONS_H
#define HELPERFUNCTIONS_H

#include <vector>
#include <random>
#include <fstream> 
#include "Rectangles.h"

double footprint(std::vector<Rectangle> rectangles);

bool two_rectangles_overlap(Rectangle rec1, Rectangle rec2);

bool rect_vec_has_overlap(std::vector<Rectangle> rectangles);

Rectangle rotate(Rectangle rec);

std::vector<Rectangle> apply_rotate(std::vector<Rectangle> rectangles);

Rectangle move(Rectangle rec);

std::vector<Rectangle> apply_move(std::vector<Rectangle> rectangles);

std::pair<Rectangle, Rectangle> swap(Rectangle rec1, Rectangle rec2);

std::vector<Rectangle> apply_swap(std::vector<Rectangle> rectangles);

std::vector<Rectangle> compare_with_xi(std::vector<Rectangle> new_rects, std::vector<Rectangle> rects, double c);

std::pair<Rectangle, int> choose_random_rect(std::vector<Rectangle> rectangles);

std::vector<Rectangle> generate_rect_collection(int vec_length, double min_size, double max_size);

void write_rects_to_file(std::string fname, std::vector<Rectangle> rectangles);

void write_footprints_to_file(std::string fname, std::vector<double> footprints);

double prompt_valid_input(std::string param_name, std::pair<double, double> interval);

#endif
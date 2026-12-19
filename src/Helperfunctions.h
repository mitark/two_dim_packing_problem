#ifndef HELPERFUNCTIONS_H
#define HELPERFUNCTIONS_H

#include <vector>
#include <random>
#include <cmath>
#include <fstream> 
#include "Rectangles.h"

double footprint(std::vector<Rectangle> rects);

bool two_rectangles_overlap(Rectangle rect1, Rectangle rect2);

bool rect_vec_has_overlap(std::vector<Rectangle> rects);

Rectangle rotate(Rectangle rect);

std::vector<Rectangle> apply_rotate(std::vector<Rectangle> rects);

Rectangle move(Rectangle rect);

std::vector<Rectangle> apply_move(std::vector<Rectangle> rects);

std::pair<Rectangle, Rectangle> swap(Rectangle rect1, Rectangle rect2);

std::vector<Rectangle> apply_swap(std::vector<Rectangle> rects);

std::vector<Rectangle> compare_with_xi(std::vector<Rectangle> new_rects, std::vector<Rectangle> rects, double c);

std::pair<Rectangle, int> choose_random_rect(std::vector<Rectangle> rects);

std::vector<Rectangle> generate_rect_collection(int vec_length, double min_size, double max_size);

void write_rects_to_file(std::string fname, std::vector<Rectangle> rects);

void write_footprints_to_file(std::string fname, std::vector<double> footprints);

double prompt_valid_input(std::string param_name, std::pair<double, double> interval);

#endif
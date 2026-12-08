#include "../include/Rectangles.hh"


// Define the constructor, Rectangle has attributes position and area
Rectangle::Rectangle(double x, double y, double z, double width, double length) : position{ std::vector{x, y, z} }, area{ width*length } {}

Rectangle::~Rectangle() {}
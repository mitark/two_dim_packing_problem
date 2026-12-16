#include "Rectangles.h"

// The constructor to set values, Rectangle has attributes x1, y1, x2, y2 and area
Rectangle::Rectangle(double x, double y, double width, double height){
    x1 = x;
    y1 = y;
    x2 = x + width;
    y2 = y + height;
    this->width = width;
    this->height = height;
    area = width * height;
}

// A function to show the rectangle
void Rectangle::show(){
    std::cout << "min x: " << x1 << ", max x: " << x2 << ", min y: "<< y1 << ", max y: " << y2 << std::endl;
    std::cout << "width: " << width << ", height: " << height << " and area: " << area << std::endl;
}

bool Rectangle::operator==(Rectangle compare_rect) {
    if (x1 == compare_rect.x1 && y1 == compare_rect.y1 && width == compare_rect.width && height == compare_rect.height) {
        return true;
    }
    return false;
}

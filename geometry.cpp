#include "geometry.h"

double circleArea(double radius, double pi) {
    return pi * radius * radius;
}

double rectangleArea(double width, double height) {
    return width * height;
}

double triangleArea(double base, double height) {
    return 0.5 * base * height;
}
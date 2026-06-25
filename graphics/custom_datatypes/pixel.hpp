#pragma once
#include "vector2d.hpp"
#include <memory>
#include <string>
#include <vector>

using namespace std;

typedef vector<string> CharPixel;

class Pixel {
public:
    Vector2d Position;
    char char_value = '@';
    Pixel(){}
    Pixel(Vector2d position, char value)
    :Position(position), char_value(value)
    {}
};

typedef vector<vector<shared_ptr<Pixel>>> PixelVec;
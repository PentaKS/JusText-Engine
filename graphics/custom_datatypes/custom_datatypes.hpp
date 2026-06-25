#pragma once
#include <string>
#include <vector>

using namespace std;

typedef vector<string> CharPixel;

enum Direction {
    DEFAULT,
    LEFT,
    UP,
    RIGHT,
    DOWN,
    ATTACK
};

enum Alignment {
    HORIZONTAL,
    VERTICAL
};

string dash_printer(const string& bracket1,
                    const string& in_char,
                    const string& not_in_char,
                    const string& bracket2,
                    int maxw,
                    int current_value){
                        string out = bracket1;
                        for(int i = 0; i < current_value; i++) {
                            out+=in_char;
                        }
                        for(int i = 0; i < maxw-current_value; i++) {
                            out+=not_in_char;
                        }
                        out += bracket2;

                        return out;
                    }

class vector2d {
public:
    float x=0, y=0;
    vector2d () {}
    vector2d (float x_comp, float y_comp):x(x_comp), y(y_comp) 
    {}

    vector2d operator + (const vector2d& rhs) const {
        return vector2d(x+rhs.x, y+rhs.y);
    }
    vector2d operator - (const vector2d& rhs) const {
        return vector2d(x-rhs.x, y-rhs.y);
    }
    vector2d operator / (float scaler) const {
        
        return vector2d(static_cast<float>((x/scaler)), static_cast<float>((y/scaler)));
    }
    vector2d operator * (float scaler) const {
        return vector2d(static_cast<float>((x*scaler)), static_cast<float>((y*scaler)));
    }

    float distance_square(const vector2d& v) {
        return (x-v.x)*(x-v.x) + (y-v.y)*(y-v.y);
    }
};
class Pixel {
public:
    vector2d Position;
    char char_value = '@';
    Pixel(){}
    Pixel(vector2d position, char value)
    :Position(position), char_value(value)
    {}
};

class bounds {
public:
    int left_bound  = 0;
    int right_bound = 0;
    int up_bound    = 0;
    int down_bound  = 0;
    bounds(){}
    bounds(int bl, int bu, int br, int bd):
    left_bound(bl), right_bound(br), up_bound(bu), down_bound(bd)
    {}
};

class bound_details {
public:
    bool is_x_bound_secured = false;
    bool is_y_bound_secured = false;
    bool is_ovarll_bound_secured = is_x_bound_secured && is_y_bound_secured;
    bound_details(){};
    bound_details(bool x_check, bool y_check)
    : is_x_bound_secured(x_check), 
      is_y_bound_secured(y_check) 
    {}
};

class bound_collisions {
public:
    bool left  = false;
    bool right = false;
    bool up    = false;
    bool down  = false;

    bound_collisions(){}
    bound_collisions(bool l, bool r, bool u, bool d):
    left(l), right(r), up(u), down(d)
    {}
    bound_collisions(Direction d, bool value) {
        if      (d == LEFT)  left  = value;
        else if (d == RIGHT) right = value;
        else if (d == UP)    up    = value;
        else if (d == DOWN)  down  = value;
        else if (d == DEFAULT){

        }
    }
};

class corner_ascii {
public:
    char top_left, top_right, bottom_left, bottom_right;
    corner_ascii(){}
    corner_ascii(char tl, char tr, char bl, char br)
    : top_left(tl), top_right(tr), bottom_left(bl), bottom_right(br)
    {}
};

class collision_info {
public:
    bool hit = false;
    int score = 0;
    collision_info(){}
};
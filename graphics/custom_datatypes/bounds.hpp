#pragma once
#include "useful_functions.hpp"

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
    int index = 0;
    bool hit = false;
    int score = 0;
    collision_info(){}
};
#pragma once
#include "../graphics/custom_datatypes/all.hpp"

class Transform {
public:
    shared_ptr<Vector2d> Position;
    shared_ptr<Vector2d> Velocity;

    Transform(){}
    Transform(Vector2d position, Vector2d velocity)
    {      
        Position = make_shared<Vector2d>(position);
        Velocity = make_shared<Vector2d>(velocity);                                             

    }
    Transform(shared_ptr<Vector2d> position, Vector2d velocity)
    :Position(position)
    {      
        Velocity = make_shared<Vector2d>(velocity);                                             

    }
};

class Acceleration {
public:
    Vector2d Rate;

    Acceleration(){}
    Acceleration(Vector2d rate):Rate(rate)
    {}
};

class Gravity:public Acceleration {
public:
    Gravity(){}
    Gravity(float rate):Acceleration(Vector2d(0, rate))
    {}
};

// class Shape {
// public:
//     Block shape;
//     Shape() {}
//     Shape(Block block): shape(block){}
//     Shape(int px, int py,int width, int height): shape(px, py, width, height){}
//     Shape(shared_ptr<Vector2d> position,Vector2d dimension): shape(position, dimension)
//     {
//     }
// };

// class CollisionShape {
// public:
//     Block shape;
//     shared_ptr<bounds> shape_bounds;
//     CollisionShape() {}
//     CollisionShape(shape2d block):shape(block){}
//     CollisionShape(int px, int py,int width, int height): shape(px, py, width, height){}
//     CollisionShape(vector2d position,vector2d dimension): shape(position, dimension)
//     {}
// };

class Score {
public:
    int score_val = 0;
    Score(){}
    Score(int val):score_val(val) {}
};

#pragma once

#include <memory>
class Vector2d {
public:
    float x=0, y=0;
    Vector2d () {}
    Vector2d (float x_comp, float y_comp):x(x_comp), y(y_comp) 
    {}

    Vector2d operator + (const Vector2d& rhs) const {
        return Vector2d(x+rhs.x, y+rhs.y);
    }

    Vector2d operator - (const Vector2d& rhs) const {
        return Vector2d(x-rhs.x, y-rhs.y);
    }
    Vector2d operator / (float scaler) const {
        
        return Vector2d(static_cast<float>((x/scaler)), static_cast<float>((y/scaler)));
    }
    Vector2d operator * (float scaler) const {
        return Vector2d(static_cast<float>((x*scaler)), static_cast<float>((y*scaler)));
    }

    float distance_square(const Vector2d& v) {
        return (x-v.x)*(x-v.x) + (y-v.y)*(y-v.y);
    }
};
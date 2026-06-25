#pragma once
#include "custom_datatypes/all.hpp"
#include "custom_datatypes/pixel.hpp"
#include "custom_datatypes/vector2d.hpp"
#include <memory>

class Shape2d {
    // void create_shape_rect() {
    //     string shape_pixel_row = "";
    //     for (int y = 0; y < surrounding_rect_dimensions.y; y++) {
    //         for (int x = 0; x < surrounding_rect_dimensions.x; x++) {
    //             shape_pixel_row+=shape_fill_char;
    //         }
    //         shape_pixel_data.push_back(shape_pixel_row);
    //         shape_pixel_row = "";
    //     }
    // }
    // shared_ptr<Vector2d> pointer_position;
    shared_ptr<Vector2d> shape_position;
    Vector2d surrounding_rect_dimensions;
    // pixel_data shape_pixel_data;
    PixelVec shape_pixel_data;

    void create_shape_rect() {
        shape_pixel_data.clear();
        vector<shared_ptr<Pixel>> shape_pixel_row;

        for (int y = 0; y < surrounding_rect_dimensions.y; y++) {
            for (int x = 0; x < surrounding_rect_dimensions.x; x++) {
                auto shape_pixel = make_shared<Pixel>(Vector2d(x, y), shape_fill_char);

                shape_pixel_row.push_back(shape_pixel);
            }
            shape_pixel_data.push_back(shape_pixel_row);
            shape_pixel_row.clear();
        } 
    }
    void create_shape_rect(const Vector2d& dimensions) {
        shape_pixel_data.clear();
        vector<shared_ptr<Pixel>> shape_pixel_row;

        for (int y = 0; y < dimensions.y; y++) {
            for (int x = 0; x < dimensions.x; x++) {
                auto shape_pixel = make_shared<Pixel>(Vector2d(x, y), shape_fill_char);

                shape_pixel_row.push_back(shape_pixel);
            }
            shape_pixel_data.push_back(shape_pixel_row);
            shape_pixel_row.clear();
        } 
    }

public:
    char shape_fill_char = ' ';

    Shape2d(){}
    Shape2d(shared_ptr<Vector2d> pos, Vector2d dims): shape_position(pos), surrounding_rect_dimensions(dims)
    {
        create_shape_rect();
    }

    Shape2d(int x, int y, int w, int h) {
        shape_position              = make_shared<Vector2d>(x, y);
        surrounding_rect_dimensions = Vector2d(w, h);
        create_shape_rect();
    }
    Shape2d(shared_ptr<Vector2d> pos, Vector2d dims, char fill_char): shape_position(pos), surrounding_rect_dimensions(dims), shape_fill_char(fill_char)
    {
        create_shape_rect();
    }

    Shape2d(int x, int y, int w, int h, char fill_char) {
        shape_position              = make_shared<Vector2d>(x, y);
        surrounding_rect_dimensions = Vector2d(w, h);
        shape_fill_char = fill_char;
        create_shape_rect();
    }


    auto get_pixel_data () const {
        return shape_pixel_data;
    }
    void set_pixel_data (const PixelVec& new_data) {
        shape_pixel_data = new_data;
    }
    float Width() const {
        return float(surrounding_rect_dimensions.x);
    }
    float height() const {
        return float(surrounding_rect_dimensions.y);
    }

    auto get_position () const {
        return shape_position;
    }
    auto get_dimensions () const {
        return surrounding_rect_dimensions;
    }

    void set_position(const shared_ptr<Vector2d>& new_position) {
        shape_position = new_position;
    }
    void set_dimension(const Vector2d& new_dimension) {
        surrounding_rect_dimensions = new_dimension;
    }


    // void scale(float factor = 1) {
    //     if (factor>0 && factor!=shape_scale) {
    //         auto center = shape_position + (surrounding_rect_dimensions/2);
    //         auto dimensions = surrounding_rect_dimensions * factor;
    //         scale_shape_position = center - (dimensions/2);

    //         shape_pixel_data.clear();
    //         create_shape_rect(dimensions);

    //         shape_scale = factor;
    //     }
    // }

};



// class rectangle_shape:public Shape2d {
// public:
//     rectangle_shape(){};
//     rectangle_shape(Vector2d position, Vector2d dimensions)
//     : Shape2d(position, dimensions)
//     {}
//     rectangle_shape(Vector2d position, Vector2d dimensions, char fill_char)
//     : Shape2d(position, dimensions, fill_char)
//     {}

//     void set_position(const Vector2d& new_position){shape_position = new_position;}
//     void set_position(int x, int y) {shape_position = Vector2d(x, y);}
//     void set_fill_char(char fill_char) {shape_fill_char = fill_char;}
//     void set_origin(const Vector2d& new_origin) {shape_position = shape_position - new_origin;}
//     void set_origin(int x, int y) {shape_position = shape_position - Vector2d(x, y);}



//     Vector2d get_position() {return shape_position;}


// };

// class circle_shape:public Shape2d {
//     // void create_circle() {
//     //     auto dims = surrounding_rect_dimensions;
//     //     auto radius = int(dims.x/2);
//     //     for (int y = 0; y < dims.y; y++) {
//     //         for (int x = 0; x < dims.x; x++) {
//     //             if (radius*radius > (shape_position + (dims / 2)).distance_square(Vector2d(x, y))) {
//     //                 shape_pixel_data[y][x] = ' ';
//     //             }
//     //         }
//     //     }
//     // }
// public:
//     circle_shape(){}
//     circle_shape(Vector2d position, int radius)
//     : Shape2d(position, 
//       Vector2d(2*radius, 2*radius)) 
//     {
//         // create_circle();
//     }
//     circle_shape(Vector2d position, int radius, char fill_char)
//     : Shape2d(position, 
//       Vector2d(2*radius, 2*radius), fill_char) 
//     {
//         // create_circle();
//     }
// };
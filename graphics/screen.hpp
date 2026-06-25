#pragma once

#include "custom_datatypes/all.hpp"
#include "shapes.hpp"
#include <conio.h>
#include <string>
#include "block.hpp"
#include "text.hpp"

class Screen {
    int width, height;
    CharPixel pixels;
    void create_screen() {
        string pixel_row = "";
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                pixel_row+=fill_character;
            }
            pixels.push_back(pixel_row);
            pixel_row = "";
        }
    }
    string pixel_string() {
        string full_string = "";
        int itr = 0;
        for (auto & pixel_row : pixels){
            if (itr < pixels.size()-1) {
                full_string+=pixel_row+"\n";
            } else { 
                full_string+=pixel_row;
            }
            itr++;
        }
        return full_string;
    }
    bound_details within_bounds(int x, int y) {
        bool x_check = x >= 0 && x < width;
        bool y_check = y >= 0 && y < height;

        bound_details result(x_check, y_check);
        return result;
    }
    bound_details within_bounds(int x, int y, 
                       int min_bound_x, 
                       int max_bound_x, 
                       int min_bound_y, 
                       int max_bound_y
                    ) {
        bool x_check = x >= min_bound_x && x < max_bound_x;
        bool y_check = y >= min_bound_y && y < max_bound_y;

        bound_details result(x_check, y_check);
        return result;
    }
public:
    
    char fill_character = '@';

    Screen(){}
    Screen(int w_width, int w_height): width(w_width), height(w_height) 
    {
        create_screen();
    }
    Screen(int w_width, int w_height, char f): width(w_width), height(w_height), fill_character(f)
    {
        create_screen();
    }

    void display() {
        // cout << pixel_string();
        for (auto & s: pixels) {
            cout << s << endl;
        }

        system(" ");
        cout << "\033[H" << flush;
    }

    void modify_pixel(int x, int y, char new_fill_character, bool tell = true) {
        bound_details pixel_bound_info = within_bounds(x, y);
        if (pixel_bound_info.is_ovarll_bound_secured == true){
            pixels[y][x] = new_fill_character;
        } else {
            if (tell  == true) {
            cout << "not in screen { " << x << ", " << y << " }" << endl;
            cout << boolalpha;
            cout << "bound secured ?: "
                 << "x: " << pixel_bound_info.is_x_bound_secured 
                 << ",  "
                 << "y: " << pixel_bound_info.is_y_bound_secured << endl;
            } 
        }
    }

    const string      get_pixel_string() {return pixel_string();}
    const CharPixel& get_pixels() const{return pixels;} 
    const bounds     get_bounding_box() {return bounds(0, 0, width, height);}



    void draw(const Shape2d& shape);
    void draw(const Block& block);
    void draw(const Text& txt, int x, int y);
    void clear();
    int Width() const {return width;}
    int Height() const {return height;}
    // int ask_locater = 0;
    // string ask_stream(int px, int py) {
    //     string s;
    //     if (kbhit()) {
    //         char c = 32;
    //         while(c!=13) {
    //             c = getch();
    //             // clear();
    //             modify_pixel(px + ask_locater, py, c);
    //             s += c;
    //             display();
    //             ask
    //         }
    //     }
    //     return s; 
    // }
};

void Screen::draw(const Text& txt, int x, int y) {
    int it_y = 0;
    for(auto& t : txt.Text_Lines){
        int it_x = 0;
        for(auto &c: t){
            modify_pixel(x + it_x, y + it_y, c);

            it_x++;
        }
        it_y++;
    }
}

void Screen::draw(const Shape2d& shape) {
    auto start = shape.get_position();
    // auto dims  = shape.surrounding_rect_dimensions;
    auto dims = shape.get_dimensions();
    auto end   = *start + dims;
    /*
        start------------------+
          |                    |
          |        screen      |
          |                    |
          |                    |
          +-------------------end
    */

    if (start->x < 0) {
        start->x = 0;
        /*
      start------------+
        |              |
        |  box   1-----|--------------------+
        |        |     |                    |
        +--------------+                    |
                 |                          |
                 |           screen         |
                 |                          |
                 |                          |
                 +--------------------------+

         1: start to draw from here 
            and 1 is just (0, 0) on screen 
        */
    }
    if (start->y < 0) {
        start->y = 0;
    }
    if (end.x >= width) {
        end.x = width;
        /*
        +----------------------------+
        |                            |
        |        screen      start---|------+
        |                      |     |      |
        +----------------------------1      |
                               |       box  |
                               +-----------end

         1: end is just (width, height on the screen);
        */
    }
    if (end.y >= height) {
        end.y = height;
    }

    // for (int y = start.y, i = 0; y < end.y && i < dims.y; y++, i++) {
    //     for (int x = start.x, j = 0; x < end.x && j < dims.x; x++, j++) {
    //         // cout << "fine here " << x << " " << y  << " " << shape.shape_CharPixel.size()<< endl;
    //         pixels[y][x] = shape.shape_CharPixel[i][j];
    //     }
    // }
    auto data = shape.get_pixel_data();
    for (int y = start->y, i = 0; y < end.y && i < dims.y; y++, i++) {
        for (int x = start->x, j = 0; x < end.x && j < dims.x; x++, j++) {
            // cout << "fine here " << x << " " << y  << " " << shape.shape_CharPixel.size()<< endl;
            auto pixel = data[i][j];
            // auto abs_position = pixel->Position + shape.shape_position;
            // int py     = abs_position.y;
            // int px     = abs_position.x;

            pixels[y][x] = pixel->char_value;
        }
    }

    // for (auto & pixel_row: shape.shape_pixel_data){
    //     for(auto & pixel: pixel_row) {
    //         auto abs_position = pixel->Position + shape.shape_position;
    //         int py     = static_cast<int> (round(abs_position.y));
    //         int px     = static_cast<int> (round(abs_position.x));

    //         pixels[py][px] = pixel->char_value;
    //     }
    // }
}

void Screen::draw(const Block& block) {
    draw(block.shape);

}

void Screen::clear() {
    pixels.clear();
    create_screen();
}

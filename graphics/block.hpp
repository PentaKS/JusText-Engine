#pragma once


#include "custom_datatypes/vector2d.hpp"
#include "shapes.hpp"
#include "text.hpp"
#include <memory>

class Block {
    // automatically adjust the x to 2x.
public:
    Shape2d shape;
    shared_ptr<Vector2d> Position;
    Vector2d Dimension;
    Block(){}
    Block(shared_ptr<Vector2d> position, Vector2d dimension){
        auto p = position;
        auto d = dimension;
        p->x*=2; d.x*=2;
        shape = Shape2d(p, d);
    }
    Block(int x, int y, int w, int h){
        shape = Shape2d(2*x, y, 2*w, h);
    }
    Block(shared_ptr<Vector2d> position, Vector2d dimension, char fill_char){
        auto p = position;
        auto d = dimension;
        p->x*=2; d.x*=2;
        shape = Shape2d(p, d, fill_char);
    }

    Block(int x, int y, int w, int h, char fill_char){
        shape = Shape2d(2*x, y, 2*w, h, fill_char);
    }
    
    float Width() const {
        return float(shape.Width());
    }
    float Height() const {
        return float(shape.height());
    }
    auto get_position () const {
        return shape.get_position();
    }
    auto get_dimensions () const {
        return shape.get_dimensions();
    }
    void set_position(const shared_ptr<Vector2d>& new_position) {
        shape.set_position(new_position);
    }
    void set_dimension(const Vector2d& new_dimension) {
        shape.set_dimension(new_dimension);
    }



    Text inner_text;

        void set_inner_text(const string& paragraph, int gapx = 1, int gapy = 2) {

        inner_text = Text(paragraph);

        string line;
        int itr = 0, line_count = 0;
        for (auto & c : inner_text.Paragraph) {
            line += c;
            if (itr >= shape.Width() && line_count > 1) {
                inner_text.Text_Lines.push_back(line);
                line.clear();
                line_count++;
            }
            itr++; 
        }

        if (line_count == 0) {
            inner_text.Text_Lines.push_back(paragraph);
            line.clear();
        }

        int y = 0;
        for (auto & line: inner_text.Text_Lines) {
            int x = 0;
            for (auto & c : line) {
                auto box = shape.get_pixel_data();
                if (x+gapx < shape.get_dimensions().x - 1) {
                    box[y+gapy][x+gapx]->char_value = inner_text.Text_Lines[y][x];
                    x++;
                }
                shape.set_pixel_data(box);
            }
            y++;
        }


    }
    void set_inner_text(const vector<string>& text_lines, int gapx = 1, int gapy = 2) {
        inner_text = Text(text_lines);

        string paragraph;
        for (auto & lines : inner_text.Text_Lines) {
            paragraph += lines + " ";
        }

        inner_text.Paragraph = paragraph;

        int y = 0;
        for (auto & line: inner_text.Text_Lines) {
            int x = 0;
            for (auto & c : line) {
                auto box = shape.get_pixel_data();
                if (x+gapx < shape.get_dimensions().x - 1) {
                    box[y+gapy][x+gapx]->char_value = inner_text.Text_Lines[y][x];
                    x++;
                }
                shape.set_pixel_data(box);
            }
            y++;
        }
    }

};
#pragma once
#include <string>

using namespace std;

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
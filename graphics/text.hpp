#pragma once
#include <string>
#include <vector>
using namespace std;

class Text {

public:
    vector<string> Text_Lines;
    string         Paragraph;
    Text(){}
    Text(const vector<string>& text_lines): Text_Lines(text_lines){}
    Text(const string& paragraph): Paragraph(paragraph){}
};
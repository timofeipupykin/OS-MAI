#include "solution.hpp"

std::string toLowerCase(std::string str){
    for (int i = 0; i < str.size(); i++) {
        char c = str[i];
        if (c >= 65 && c <= 92) {
            c += 32;
            str[i] = c;
        }
    }
    return str;
}

std::string removeExtraSpaces(std::string str) {
    std::string result_str = "";
    bool prev_char = false;
    for (char c : str) {
        if (c == ' ') {
            if (!prev_char) {
                result_str += c;
                prev_char = true;
            }
        }
        else {
            result_str += c;
            prev_char = false;
        }
    }
    return result_str;
}
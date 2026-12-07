#include <fstream>
#include <iostream>
#include <cstdint>
#include <vector>
#include <string>

// Replaced custom types with standard std::string and fixed pointer access to string indexing
int hex(std::string line) {
    int num = 0;
    for (int i = 0; line[i] != ':' && line[i] != '\0'; i++) {
        num *= 16;
        char lttr = line[i]; // Fixed missing type/semicolon
        if(lttr <= '9' && lttr >= '0') { // Fixed bounds to include '0'
            num += lttr - '0'; }
        if(lttr <= 'F' && lttr >= 'A') { // Fixed bounds to include 'A'
            num += (lttr - 'A' + 10); } // Added hex offset
        if(lttr <= 'f' && lttr >= 'a') { // Fixed bounds to include 'a'
            num += (lttr - 'a' + 10); } // Added hex offset
    }
    return num; // Added missing return statement
}

// Fixed pointer mutation logic by passing 'i' as a reference so it mutates main's index
std::string next(std::vector<std::string> &lines, int &i) {
    i++;
    return lines[i];
}

int main() {
    uint8_t ram[1048576] = {0}; // Added structural array braces
    std::ifstream instructions("instructions");
    if(!instructions.is_open()) {
        std::cerr << "Error opening file!\n";
        return 1;
    }
    std::vector<std::string> lines;
    std::string temp_line; // Created temporary string to receive streaming data
    while(std::getline(instructions, temp_line)) { lines.push_back(temp_line); } // Filled vector line by line

    lines.push_back("!\0");

    for (int i = 0; lines[i] != "!"; i++) {
        if (lines[i] == "inc;") {
            ram[hex(next(lines,i))]++;
        } else if (lines[i] == "dec;") {
            ram[hex(next(lines,i))]--;
        } else if (lines[i] == "add;") {
            // Evaluated sequence variables to avoid C++ order-of-evaluation ambiguity traps
            int dest = hex(next(lines,i));
            int src = hex(next(lines,i));
            ram[dest] += ram[src];
        } else if (lines[i] == "sub;") {
            int dest = hex(next(lines,i));
            int src = hex(next(lines,i));
            ram[dest] -= ram[src];
        } else if (lines[i] == "mult;") {
            int dest = hex(next(lines,i));
            int src = hex(next(lines,i));
            ram[dest] *= ram[src];
        } else if (lines[i] == "div;") {
            int dest = hex(next(lines,i));
            int src = hex(next(lines,i));
            ram[dest] /= ram[src];
        } else if (lines[i] == "mov;") {
            int dest = hex(next(lines,i));
            int src = hex(next(lines,i));
            ram[dest] = ram[src];
        } else if (lines[i] == "dup;") {
            ram[hex(next(lines,i))] *= 2;
        } else if (lines[i] == "half;") {
            ram[hex(next(lines,i))] /= 2;
        } else if (lines[i] == "/*") {
            while (lines[i] != "*/") { next(lines,i); } // Fixed functional brackets access syntax
        } else if (lines[i] == "if") {
            int istrue = 1;
            std::string condition = next(lines,i); // Cached state to prevent sequence skip bugs
            if(condition == "eq;") {
                int a = hex(next(lines,i));
                int b = hex(next(lines,i));
                istrue = ram[a] == ram[b];
            } else if(condition == "big;") {
                int a = hex(next(lines,i));
                int b = hex(next(lines,i));
                istrue = ram[a] > ram[b];
            } else if(condition == "less;") {
                int a = hex(next(lines,i));
                int b = hex(next(lines,i));
                istrue = ram[a] < ram[b];
            } else if(condition == "bigoreq;") {
                int a = hex(next(lines,i));
                int b = hex(next(lines,i));
                istrue = ram[a] >= ram[b];
            } else if(condition == "lessoreq;") {
                int a = hex(next(lines,i));
                int b = hex(next(lines,i));
                istrue = ram[a] <= ram[b];
            } else if(condition == "0;") {
                istrue = ram[hex(next(lines,i))] == 0;
            } else if(condition == "even;") {
                istrue = ram[hex(next(lines,i))] % 2 == 0;
            } else if(condition == "odd;") {
                istrue = ram[hex(next(lines,i))] % 2 == 1;
            }
            
            if(next(lines,i) == "flip;") {
                istrue = !istrue;
            }

            if(!istrue) {
                while (lines[i] != "end") { next(lines,i); } // Fixed syntax execution call
            }
        } else if (lines[i] == "retlp;") {
            while(lines[i] != "loop;") { i--; }
        } else if (lines[i] == "jmp;") {
            i = hex(next(lines,i)) - 1; // Added -1 modifier so the loop's upcoming i++ doesn't overshoot your jump line
        } else if (lines[i] == "out;") {
            std::cout << static_cast<char>(ram[hex(next(lines,i))]);
        } else if (lines[i] == "in;") {
            char temp;
            std::cin >> temp;
            ram[hex(next(lines,i))] = static_cast<int>(temp);
        }
    }

    return 0;
}
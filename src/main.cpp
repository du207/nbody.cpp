#include <iostream>
#include <fstream>
#include <sstream>
#include "game.hpp"
#include "utils.hpp"

bool read_preset(State& state, const char* filename);
void obj_add(State& state, std::string& value);

int main(int argc, char **argv) {
    State state;

    if (argc != 2) {
        std::cout << "Only one argument needed" << std::endl;
        return 1;
    }

    if (!read_preset(state, argv[1])) {
        std::cout << "Reading preset failed" << std::endl;
        return 1;
    }

    
    Game game(std::move(state));
    
    if (!game.init())
        return -1;

    game.run();
    game.shutdown();

    return 0;
}

bool read_preset(State& state, const char* filename) {
    std::ifstream file(filename);

    if(!file.is_open()) {
        std::cout << "Cannot read preset file" << std::endl;
        return false;
    }

    std::string line;
    std::vector<std::string> split_line;
    std::string field, value;

    while (std::getline(file, line)) {
        utils::stringTrim(line);
        if (line.empty()) continue;

        utils::stringSplit(line, ':', split_line);
        field = split_line[0];
        value = split_line[1];

        utils::stringTrim(field);
        utils::stringTrim(value);

        if (field == "HZ") {
            state.fixed_dt = 1.0 / std::stoi(value);
        } else if (field == "W") {
            state.win_w = std::stoi(value);
        } else if (field == "H") {
            state.win_h = std::stoi(value);
        } else if (field == "VIEW") {
            state.setScale(std::stod(value));
        } else if (field == "TIME") {
            state.setTimeScale(std::stoi(value));
        } else if (field == "OBJ") {
            obj_add(state, value);
        } else {
            std::cout << "Unknown field name" << std::endl;
            return false;
        }
    }
    
    return true;
}

void obj_add(State& state, std::string& value) {
    std::vector<std::string> split_obj, split_prop;
    char prop_name;
    std::string prop_value;
    utils::stringSplit(value, ';', split_obj);

    double mass = 1, radius = 10;
    Vector2 posi(0,0), velocity(0,0);
    int r = 255, g = 255, b = 255;

    for (auto& prop : split_obj) {
        utils::stringTrim(prop);
        utils::stringSplit(prop, ' ', split_prop);
        prop_name = split_prop[0][0];
        prop_value = split_prop[1];

        std::vector<std::string> split_value;

        switch (prop_name) {
            case 'M':
                mass = std::stod(prop_value);
                break;

            case 'R':
                radius = std::stod(prop_value);
                break;

            case 'P':
                utils::stringSplit(prop_value, ',', split_value);
                posi.x =  std::stod(split_value[0]);
                posi.y =  std::stod(split_value[1]);
                break;

            case 'V':
                utils::stringSplit(prop_value, ',', split_value);
                velocity.x =  std::stod(split_value[0]);
                velocity.y =  std::stod(split_value[1]);
                break;

            case 'C':
                utils::stringSplit(prop_value, ',', split_value);
                r = std::stoi(split_value[0]);
                g = std::stoi(split_value[1]);
                b = std::stoi(split_value[2]);
                break;

            default: break;
        }
    }
    
    state.addObject(mass, radius, posi, velocity, r, g, b);
}
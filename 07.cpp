#include <algorithm>
#include <charconv>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>
// not compatiable with import std;
#include "z3++.h"

using namespace std;
using namespace std::ranges::views;

struct instruction {
    string location;
    int x;
    int y;

    enum describe { at, from, between };

    describe desc;
    string from_loc;
    int fromx;
    int fromy;
    string between0;
    string between1;
};

instruction str_ins(const string& str) {
    instruction ins;
    ins.x = ins.y = ins.fromx = ins.fromy = 0;
    auto b0                               = str.find(' ');
    ins.location                          = str.substr(0, b0);
    size_t desc_pos                       = 0;
    if ((desc_pos = str.find("at")) != string::npos) {
        ins.desc    = instruction::at;
        auto comma  = str.find(',', desc_pos);
        auto num_p1 = str[desc_pos + 3] == '+' ? desc_pos + 4 : desc_pos + 3;
        auto num_p2 = str[comma + 1] == '+' ? comma + 2 : comma + 1;
        from_chars(str.data() + num_p1, str.data() + comma, ins.x);
        from_chars(str.data() + num_p2, str.data() + str.length(), ins.y);
    } else if ((desc_pos = str.find("from")) != string::npos) {
        ins.desc     = instruction::from;
        ins.from_loc = str.substr(desc_pos + 5);
        auto comma   = str.find(',', b0);
        auto num_p1  = str[b0 + 4] == '+' ? b0 + 5 : b0 + 4;
        auto num_p2  = str[comma + 1] == '+' ? comma + 2 : comma + 1;
        from_chars(str.data() + num_p1, str.data() + comma, ins.fromx);
        from_chars(str.data() + num_p2, str.data() + desc_pos - 1, ins.fromy);
    } else {
        ins.desc     = instruction::between;
        desc_pos     = str.find("between");
        auto andpos  = str.find("and", desc_pos);
        ins.between0 = str.substr(desc_pos + 8, andpos - 1 - (desc_pos + 8));
        ins.between1 = str.substr(andpos + 4);
    }
    return ins;
}

void part1() {
    ifstream input{"input/07"};
    map<string, pair<int, int>> location_map;
    vector<instruction> instruction_vec;
    for (string line; getline(input, line);) {
        instruction_vec.push_back(str_ins(line));
    }
    /*
    for (const auto& ins : instruction_vec) {
        println("{},{},{},{},{},{},{},{}", ins.location, ins.x, ins.y, ins.fromx, ins.fromy, ins.from_loc, ins.between0, ins.between1);
    }
    */
    while (true) {
        if (location_map.contains("SHOVEL")) {
            println("{}", location_map["SHOVEL"]);
            break;
        }

        for (const auto& ins : instruction_vec) {
            if (location_map.contains(ins.location)) {
                continue;
            }
            switch (ins.desc) {
            case instruction::at:
                location_map[ins.location] = {ins.x, ins.y};
                break;
            case instruction::from:
                if (location_map.contains(ins.from_loc)) {
                    location_map[ins.location] = {location_map[ins.from_loc].first + ins.fromx,
                                                  location_map[ins.from_loc].second + ins.fromy};
                }
                break;
            case instruction::between:
                if (location_map.contains(ins.between0) && location_map.contains(ins.between1)) {
                    location_map[ins.location] = {(location_map[ins.between0].first + location_map[ins.between1].first) / 2,
                                                  (location_map[ins.between0].second + location_map[ins.between1].second) / 2};
                }
                break;
            }
        }
    }
}

// use z3
// 在 p1 的基础上扩展，根据点之间的关系，可以找到100组坐标相同的点，这些组中的点等价，
// at 同样的坐标， from 同样的点同样的距离，between 同样的两个点，可能顺序不同，
// 正算from 反算 from, between 中已知任意两点求第三个点，
// 以上方法都只能得到460个点的坐标，还有一大半不能算出来，
// z3 要用 real_const, int_const 会差 -9/-18，
// z3 与 import std 不兼容。
void part2() {
    ifstream input{"input/07"};
    vector<instruction> instruction_vec;
    for (string line; getline(input, line);) {
        instruction_vec.push_back(str_ins(line));
    }

    z3::context ctx;
    z3::solver s(ctx);

    unordered_map<string, z3::expr> vars;
    for (const auto& ins : instruction_vec) {
        // int_const calc the wrong answer
        vars.emplace(ins.location + "_x", ctx.real_const((ins.location + "_x").c_str()));
        vars.emplace(ins.location + "_y", ctx.real_const((ins.location + "_y").c_str()));
        switch (ins.desc) {
        case instruction::at:
            break;
        case instruction::from:
            vars.emplace(ins.from_loc + "_x", ctx.real_const((ins.from_loc + "_x").c_str()));
            vars.emplace(ins.from_loc + "_y", ctx.real_const((ins.from_loc + "_y").c_str()));
            break;
        case instruction::between:
            vars.emplace(ins.between0 + "_x", ctx.real_const((ins.between0 + "_x").c_str()));
            vars.emplace(ins.between0 + "_y", ctx.real_const((ins.between0 + "_y").c_str()));
            vars.emplace(ins.between1 + "_x", ctx.real_const((ins.between1 + "_x").c_str()));
            vars.emplace(ins.between1 + "_y", ctx.real_const((ins.between1 + "_y").c_str()));
            break;
        }
    }

    for (const auto& ins : instruction_vec) {
        switch (ins.desc) {
        case instruction::at:
            s.add(vars.at(ins.location + "_x") == ins.x);
            s.add(vars.at(ins.location + "_y") == ins.y);
            break;
        case instruction::from:
            s.add(vars.at(ins.location + "_x") == vars.at(ins.from_loc + "_x") + ins.fromx);
            s.add(vars.at(ins.location + "_y") == vars.at(ins.from_loc + "_y") + ins.fromy);
            break;
        case instruction::between:
            s.add(vars.at(ins.location + "_x") == (vars.at(ins.between0 + "_x") + vars.at(ins.between1 + "_x")) / 2);
            s.add(vars.at(ins.location + "_y") == (vars.at(ins.between0 + "_y") + vars.at(ins.between1 + "_y")) / 2);
            break;
        }
    }

    if (s.check() == z3::sat) {
        z3::model m = s.get_model();
        cout << m.eval(vars.at("X_x")).get_numeral_int() << "," << m.eval(vars.at("X_y")).get_numeral_int() << endl;
    }
}

int main() {
    part1();
    part2();
    return 0;
}

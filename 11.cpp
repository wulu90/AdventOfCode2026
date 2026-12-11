import std;
using namespace std;

struct instruction {
    bool minus_reg;
    int64_t operand;
    optional<function<bool(int64_t, int64_t)>> condition;
    int64_t con_operand;
};

instruction parse_inst(const string& line) {
    // acc = acc + 1420116409
    // acc = -87136674121796 - acc if acc < -43695005596159

    instruction inst;
    auto spv          = line | views::split(' ') | ranges::to<vector<string>>();
    inst.minus_reg    = spv[3] == "-" ? true : false;
    auto& operand_str = inst.minus_reg ? spv[2] : spv[4];
    from_chars(operand_str.data(), operand_str.data() + operand_str.length(), inst.operand);
    if (spv.size() > 5) {
        inst.condition = (spv[7] == "<") ? function<bool(int64_t, int64_t)>(std::less<int64_t>()) : std::greater<int64_t>();
        from_chars(spv[8].data(), spv[8].data() + spv[8].length(), inst.con_operand);
    }

    return inst;
}

void exec_instruction(const instruction& inst, int64_t& acc) {
    int64_t tmp = inst.minus_reg ? -acc : acc;
    if (inst.condition) {
        if (inst.condition.value()(acc, inst.con_operand)) {
            acc = inst.operand + tmp;
        }
    } else {
        acc = inst.operand + tmp;
    }
}

void exec_all(const vector<instruction>& inst_vec, int64_t& acc) {
    for (const auto& inst : inst_vec) {
        exec_instruction(inst, acc);
    }
}

void part1() {
    ifstream input{"input/11"};
    int64_t acc = 2026;
    vector<instruction> inst_vec;
    for (string line; getline(input, line);) {
        inst_vec.push_back(parse_inst(line));
    }
    exec_all(inst_vec, acc);
    println("{}", acc);
}

vector<int64_t> calc_possible_accs(const instruction& inst, int64_t acc) {
    int64_t tmp = inst.operand - acc;
    tmp         = inst.minus_reg ? tmp : -tmp;
    vector<int64_t> poss;
    if (inst.condition) {
        // need to match codition, check the potential value satisfies the condition
        if (inst.condition.value()(tmp, inst.con_operand)) {
            poss.push_back(tmp);
        }
        // not need to match condition, check the original value not satisfies the condition
        if (!inst.condition.value()(acc, inst.con_operand)) {
            poss.push_back(acc);
        }

    } else {
        poss.push_back(tmp);
    }
    return poss;
}

void recursive(const vector<instruction>& inst_vec, size_t inx, int64_t prev_value, int64_t& count) {
    auto possible_vec = calc_possible_accs(inst_vec[inx], prev_value);
    if (inx == inst_vec.size() - 1) {
        count += possible_vec.size();
        println("{}", count);
        return;
    } else {
        if (possible_vec.empty()) {
            return;
        }
        for (auto val : possible_vec) {
            recursive(inst_vec, inx + 1, val, count);
        }
    }
}

vector<pair<int64_t, int64_t>> exec_instruction_with_range(const instruction& inst, pair<int64_t, int64_t> prev_rng) {
    auto [min, max] = prev_rng;
    vector<pair<int64_t, int64_t>> next_rng_vec;
    // bool no_condition_calc = false;
    if (inst.condition) {
        if (inst.condition->target<less<int64_t>>()) {
            if (min < inst.con_operand && max > inst.con_operand) {
                next_rng_vec.push_back({min, inst.con_operand - 1});
                next_rng_vec.push_back({inst.con_operand, max});
            } else if (max <= inst.con_operand) {
                next_rng_vec.push_back({min, max == inst.con_operand ? inst.con_operand - 1 : max});
            } else {
                // no_condition_calc = true;
                next_rng_vec.push_back(prev_rng);
                return next_rng_vec;
            }

        } else if (inst.condition->target<greater<int64_t>>()) {
            if (min < inst.con_operand && max > inst.con_operand) {
                next_rng_vec.push_back({inst.con_operand + 1, max});
                next_rng_vec.push_back({min, inst.con_operand});
            } else if (min >= inst.con_operand) {
                next_rng_vec.push_back({min == inst.con_operand ? inst.con_operand + 1 : min, max});
            } else {
                // no_condition_calc = true;
                next_rng_vec.push_back(prev_rng);
                return next_rng_vec;
            }
        }
    } else {
        next_rng_vec.push_back(prev_rng);
    }
    if (!next_rng_vec.empty()) {
        if (inst.minus_reg) {
            next_rng_vec[0] = {inst.operand - next_rng_vec[0].second, inst.operand - next_rng_vec[0].first};
        } else {
            next_rng_vec[0] = {inst.operand + next_rng_vec[0].first, inst.operand + next_rng_vec[0].second};
        }
    }
    return next_rng_vec;
}

vector<pair<double, double>> exec_instruction_with_range_double(const instruction& inst, pair<double, double> prev_rng) {
    auto [min, max] = prev_rng;
    vector<pair<double, double>> next_rng_vec;
    // bool no_condition_calc = false;
    if (inst.condition) {
        if (inst.condition->target<less<int64_t>>()) {
            if (min >= inst.con_operand) {
                return {prev_rng};
            } else if (max < inst.con_operand) {
                next_rng_vec.push_back(prev_rng);
            } else if (min < inst.con_operand && max >= inst.con_operand) {
                next_rng_vec.push_back({min, inst.con_operand - 1});
                next_rng_vec.push_back({inst.con_operand, max});
            }
        } else if (inst.condition->target<greater<int64_t>>()) {
            if (max <= inst.con_operand) {
                return {prev_rng};
            } else if (min > inst.con_operand) {
                next_rng_vec.push_back(prev_rng);
            } else if (min <= inst.con_operand && max > inst.con_operand) {
                next_rng_vec.push_back({inst.con_operand + 1, max});
                next_rng_vec.push_back({min, inst.con_operand});
            }
        }
    } else {
        next_rng_vec.push_back(prev_rng);
    }
    if (!next_rng_vec.empty()) {
        if (inst.minus_reg) {
            next_rng_vec[0] = {inst.operand - next_rng_vec[0].second, inst.operand - next_rng_vec[0].first};
        } else {
            next_rng_vec[0] = {inst.operand + next_rng_vec[0].first, inst.operand + next_rng_vec[0].second};
        }
    }
    return next_rng_vec;
}

void part2() {
    ifstream input{"input/11"};
    int64_t acc = 2026;
    vector<instruction> inst_vec;
    for (string line; getline(input, line);) {
        inst_vec.push_back(parse_inst(line));
    }
    // reverse(inst_vec.begin(), inst_vec.end());
    // int64_t count = 0;
    // recursive(inst_vec, 0, 2026, count);
    // std::println("{}", count);

    int64_t max  = 9223371036854775807;     //  numeric_limits<int64_t>::max(); 9223372036854775807
    int64_t min  = -9223371036854775808;    //  numeric_limits<int64_t>::min();-9223372036854775808
    double maxxx = numeric_limits<double>::max();
    // map<pair<int64_t, int64_t>, int64_t> rng{{{min, max}, 1}};
    map<pair<double, double>, int64_t> rng{
        {{static_cast<double>(numeric_limits<int64_t>::min()) - 100000.00, static_cast<double>(numeric_limits<int64_t>::max()) + 100000.00},
         1}};
    for (const auto& inst : inst_vec) {
        // map<pair<int64_t, int64_t>, int64_t> tmp;
        map<pair<double, double>, int64_t> tmp;
        for (auto p : rng | views::keys) {
            for (auto nextp : exec_instruction_with_range_double(inst, p)) {
                tmp[nextp] += rng[p];
            }
            // tmp.insert_range(exec_instruction_with_range(inst, p));
        }
        rng = std::move(tmp);
        println("{}", rng);
    }

    println("{}", rng[{2026, 2026}]);
}

int main() {
    part1();
    part2();
    return 0;
}

#include <z3++.h>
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

void part2() {
    ifstream input{"input/test"};
    int64_t acc = 2026;
    vector<instruction> inst_vec;
    for (string line; getline(input, line);) {
        inst_vec.push_back(parse_inst(line));
    }

    vector<int64_t> possible_val{2026};
    for (const auto& inst : inst_vec | views::reverse) {
        vector<int64_t> tmp_val;
        for (auto val : possible_val) {
            tmp_val.append_range(calc_possible_accs(inst, val));
        }
        println("{}", tmp_val.size());

        possible_val = tmp_val;
    }
    sort(possible_val.begin(), possible_val.end());
    println("{}", possible_val);
}

int main() {
    part1();
    part2();
    return 0;
}

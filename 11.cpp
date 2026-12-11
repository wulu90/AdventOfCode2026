#include <z3++.h>
import std;
using namespace std;
using namespace views;
using namespace ranges;

struct instruction {
    bool neg_reg;
    int64_t operand;
    optional<function<bool(int64_t, int64_t)>> condition;
    int64_t con_operand;
};

instruction parse_inst(const string& line) {
    // acc = acc + 1420116409
    // acc = -87136674121796 - acc if acc < -43695005596159

    instruction inst;
    auto spv          = line | split(' ') | to<vector<string>>();
    inst.neg_reg      = spv[3] == "-" ? true : false;
    auto& operand_str = inst.neg_reg ? spv[2] : spv[4];
    from_chars(operand_str.data(), operand_str.data() + operand_str.length(), inst.operand);
    if (spv.size() > 5) {
        inst.condition = (spv[7] == "<") ? function<bool(int64_t, int64_t)>(std::less<int64_t>()) : std::greater<int64_t>();
        from_chars(spv[8].data(), spv[8].data() + spv[8].length(), inst.con_operand);
    }

    return inst;
}

void exec_instruction(const instruction& inst, int64_t& acc) {
    int64_t tmp = inst.neg_reg ? -acc : acc;
    if (inst.condition) {
        if (inst.condition.value()(acc, inst.con_operand)) {
            acc = inst.operand + tmp;
        }
    } else {
        acc = inst.operand + tmp;
    }
}

void part1() {
    ifstream input{"input/11"};
    int64_t acc = 2026;
    for (string line; getline(input, line);) {
        auto inst = parse_inst(line);
        exec_instruction(inst, acc);
    }
    println("{}", acc);
}

int main(){
    part1();
    return 0;
}

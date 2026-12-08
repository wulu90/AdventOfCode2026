#include <z3++.h>
import std;
using namespace std;

void part1() {
    string seed{"gwcsktvn"};
    size_t start  = 1573;
    size_t length = 16;

    // S=n(n+1)/2

    size_t total_step = 1;
    while (total_step * (total_step + 1) / 2 < start + length) {
        ++total_step;
    }

    string password;
    password.reserve(total_step * (total_step + 1) / 2);
    password.append(seed);
    for (size_t i = 1; i <= total_step; ++i) {
        auto first = password.begin() + i - 1;
        auto last  = first + i;
        password.append(make_reverse_iterator(last), make_reverse_iterator(first));
    }

    println("{}", string_view{password.begin() + start - 1, password.begin() + start - 1 + length});
}

int main() {
    part1();
    return 0;
}

import std;
using namespace std;

void part1() {
    string seed{"gwcsktvn"};
    size_t start  = 1573;
    size_t length = 16;

    // S=n(n+1)/2

    size_t total_step = 1;
    while (seed.length() + total_step * (total_step + 1) / 2 < start + length) {
        ++total_step;
    }

    string password;
    password.reserve(seed.length() + total_step * (total_step + 1) / 2);
    password.append(seed);
    for (size_t i = 1; i <= total_step; ++i) {
        auto first = password.begin() + i - 1;
        auto last  = first + i;
        password.append(make_reverse_iterator(last), make_reverse_iterator(first));
    }

    println("{}", string_view{password.begin() + start - 1, password.begin() + start - 1 + length});
}

void part2() {
    string seed{"gwcsktvn"};
    size_t start        = 1573;
    const size_t length = 16;
    start += 100000000000000;
    // S=n(n+1)/2

    size_t total_step = 1;
    while (seed.length() + total_step * (total_step + 1) / 2 < start + length) {
        ++total_step;
    }
    println("{}", total_step);

    array<size_t, length> inx_array;
    for (size_t i = 0; i < length; ++i) {
        inx_array[i] = start + i;
    }

    auto total_len = total_step * (total_step + 1) / 2 + seed.length();

    for (size_t j = length; j >= 1; --j) {
        inx_array[j - 1] = total_step - 1 + (total_len - inx_array[j - 1]);
    }

    println("{}", inx_array);

    total_step = 10000;
    string password;
    password.reserve(seed.length() + total_step * (total_step + 1) / 2);
    password.append(seed);
    for (size_t i = 1; i <= total_step; ++i) {
        auto first = password.begin() + i - 1;
        auto last  = first + i;
        password.append(make_reverse_iterator(last), make_reverse_iterator(first));
    }

    string pass;
    pass.resize(16);
    for (size_t i = 0; i < 16; ++i) {
        pass[i] = password[inx_array[i]];
    }
    println("{}", pass);
}

int main() {
    part1();
    part2();
    return 0;
}

import std;
using namespace std;
using namespace std::views;

size_t shortest_instructions_length(const string& line) {
    size_t sil = line.length();
    for (size_t i = 1; i < line.length(); ++i) {
        string pattern = line.substr(0, i);

        auto data = line | chunk(i) | drop(1) | views::transform([](auto&& subv) { return string_view{subv}; });

        auto p = [&pattern](auto sv) -> bool {
            auto len = min(pattern.length(), sv.length());
            for (size_t i = 0; i < len; ++i) {
                if (pattern[i] == '?' || sv[i] == '?') {
                    if (pattern[i] == '?') {
                        pattern[i] = sv[i];
                    }
                } else if (pattern[i] != sv[i]) {
                    return false;
                }
            }
            return true;
        };

        if (all_of(data.begin(), data.end(), p)) {
            // println("{},{}", pattern, line);
            sil = i;
            break;
        }
    }
    return sil;
}

void test_p1() {
    println("{}", shortest_instructions_length("rgbrgbrgbr"));
    println("{}", shortest_instructions_length("?rv"));
    println("{}", shortest_instructions_length("o??v???y"));
    println("{}", shortest_instructions_length("??bg?v??"));
    println("{}", shortest_instructions_length("??b?????"));
    println("{}", shortest_instructions_length("???"));
    println("{}", shortest_instructions_length("v?y"));
}

void part1() {
    ifstream input{"input/04"};

    size_t sum = 0;
    for (string line; getline(input, line);) {
        sum += shortest_instructions_length(line);
    }

    println("{}", sum);
}

void part2() {
    ifstream input{"input/04"};

    string longbarcode;
    for (string line; getline(input, line);) {
        longbarcode.append(line);
    }

    println("{}", shortest_instructions_length(longbarcode));
}

int main() {
    // test_p1();
    part1();
    part2();
    return 0;
}

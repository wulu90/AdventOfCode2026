import std;

void part1() {
    std::ifstream input{"input/02"};

    std::map<char, int> color_inx{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

    int inx_curr = 0;
    int dist     = 0;

    for (char c; input >> c;) {
        int n = color_inx[c];
        if (n > inx_curr) {
            dist += n - inx_curr;
        } else if (n < inx_curr) {
            dist += n + 6 - inx_curr;
        } else {
            dist += 6;
        }
        inx_curr = n;
    }

    std::println("{}", dist);
}

void part2() {
    std::ifstream input{"input/02"};

    std::map<char, int> color_inx{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

    std::map<char, int> color_count;
    for (char c; input >> c;) {
        ++color_count[c];
    }

    // std::println("{}", color_count);

    int dist        = 0;
    char color_curr = 'r';
    for (char c : "rvbgyo") {
        if (color_count.contains(c)) {
            int n = color_inx[c];

            if (color_inx[c] <= color_inx[color_curr]) {    // = for first 'r'
                dist += n + 6 - color_inx[color_curr];
            } else {
                dist += n - color_inx[color_curr];
            }

            dist += 6 * (color_count[c] - 1);

            color_curr = c;
        }
    }

    std::println("{}", dist);
}

int main() {
    part1();
    part2();
    return 0;
}

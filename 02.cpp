import std;

void part1() {
    std::ifstream input{"input/02"};

    std::map<char, int> color_inx{{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

    int inx_curr = 0;
    int dist = 0;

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

int main() {
    part1();
    return 0;
}

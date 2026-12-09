import std;
using namespace std;

enum class direction : uint8_t { top, right, bottom, left };

const static array<direction, 4> dirs{direction::top, direction::right, direction::bottom, direction::left};
const static array<array<int, 2>, 4> dir_delta{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};

bool deduce_specific_shape(vector<string>& mainboard, size_t r, size_t c) {
    bool can_deduce = false;
    uint8_t conn    = 0;
    uint8_t dotn    = 0;
    for (auto dir : dirs) {
        auto nr = r + dir_delta[static_cast<uint8_t>(dir)][0];
        auto nc = c + dir_delta[static_cast<uint8_t>(dir)][1];
        if (nr >= mainboard.size() || nc >= mainboard.front().size()) {
            continue;
        }
        auto c = mainboard[nr][nc];
        if (c == '#')
            continue;
        switch (dir) {
        case direction::top:
            if (c == '.' || c == '|' || c == '7' || c == 'F') {
                conn |= 1 << 0;
            }
            if (c == '.')
                dotn |= 1 << 0;
            break;
        case direction::right:
            if (c == '.' || c == '-' || c == '7' || c == 'J') {
                conn |= 1 << 1;
            }
            if (c == '.')
                dotn |= 1 << 1;
            break;
        case direction::bottom:
            if (c == '.' || c == '|' || c == 'L' || c == 'J') {
                conn |= 1 << 2;
            }
            if (c == '.')
                dotn |= 1 << 2;
            break;
        case direction::left:
            if (c == '.' || c == '-' || c == 'F' || c == 'L') {
                conn |= 1 << 3;
            }
            if (c == '.')
                dotn |= 1 << 3;
            break;
        }
    }
    // 当可连接的方向大于2个时，去除掉该方向上是点的可能
    if (popcount(conn) > 2) {
        conn ^= dotn;
    }
    can_deduce = (popcount(conn) == 2);
    if (can_deduce) {
        if (conn == 0b0011) {
            mainboard[r][c] = 'L';
        } else if (conn == 0b0101) {
            mainboard[r][c] = '|';
        } else if (conn == 0b1001) {
            mainboard[r][c] = 'J';
        } else if (conn == 0b0110) {
            mainboard[r][c] = 'F';
        } else if (conn == 0b1010) {
            mainboard[r][c] = '-';
        } else if (conn == 0b1100) {
            mainboard[r][c] = '7';
        }
    }
    return can_deduce;
}

void part1() {
    ifstream input{"input/09"};
    vector<string> mainboard;
    for (string line; getline(input, line);) {
        mainboard.push_back(line);
    }

    size_t deduced = numeric_limits<size_t>::max();
    while (deduced != 0) {
        deduced = 0;
        for (size_t i = 0; i < mainboard.size(); ++i) {
            for (size_t j = 0; j < mainboard.front().size(); ++j) {
                if (mainboard[i][j] != '.') {
                    continue;
                }
                if (deduce_specific_shape(mainboard, i, j)) {
                    ++deduced;
                }
            }
        }
    }

    // for (auto& s : mainboard) {
    //    println("{}", s);
    //}

    uint64_t print_ms = 0;
    uint64_t shape_ms = 0;
    for (size_t i = 0; i < mainboard.size(); ++i) {
        for (size_t j = 0; j < mainboard.front().size(); ++j) {
            auto c = mainboard[i][j];
            if (c == '#' || c == '.')
                continue;

            switch (c) {
            case '|': shape_ms = 2; break;
            case '-': shape_ms = 3; break;
            case 'F': shape_ms = 5; break;
            case '7': shape_ms = 7; break;
            case 'L': shape_ms = 11; break;
            case 'J': shape_ms = 13; break;
            }
            print_ms += shape_ms * (1 + i + j * 1000);
        }
    }
    println("{}", print_ms);
}

int main() {
    part1();
    return 0;
}

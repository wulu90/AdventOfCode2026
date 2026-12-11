import std;
using namespace std;

enum class direction : uint8_t { top, right, bottom, left };

const static array<direction, 4> dirs{direction::top, direction::right, direction::bottom, direction::left};
const static array<array<int, 2>, 4> dir_delta{{{-1, 0}, {0, 1}, {1, 0}, {0, -1}}};

pair<uint8_t, uint8_t> calc_conn_dotn(const vector<string>& mainboard, size_t r, size_t c) {
    uint8_t conn = 0;
    uint8_t dotn = 0;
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
    return {conn, dotn};
}

bool deduce_specific_shape(vector<string>& mainboard, size_t r, size_t c) {
    bool can_deduce   = false;
    auto [conn, dotn] = calc_conn_dotn(mainboard, r, c);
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

bool check_shape_conn(const vector<string>& mainboard, size_t r, size_t c, direction dir) {
    auto nr = r + dir_delta[static_cast<uint8_t>(dir)][0];
    auto nc = c + dir_delta[static_cast<uint8_t>(dir)][1];
    if (nr >= mainboard.size() || nc >= mainboard.front().size()) {
        return false;
    }
    auto ds = mainboard[nr][nc];    // shape next direction
    switch (dir) {
    case direction::top:    return ds == '|' || ds == '7' || ds == 'F' || ds == '.';
    case direction::right:  return ds == '-' || ds == '7' || ds == 'J' || ds == '.';
    case direction::bottom: return ds == '|' || ds == 'J' || ds == 'L' || ds == '.';
    case direction::left:   return ds == '-' || ds == 'L' || ds == 'F' || ds == '.';
    }
}

vector<char> possible_shapes(const vector<string>& mainboard, size_t r, size_t c) {
    auto [conn, dotn] = calc_conn_dotn(mainboard, r, c);
    vector<char> possible_shapes;

    if ((conn & 0b0011) == 0b0011 && check_shape_conn(mainboard, r, c, direction::top) &&
        check_shape_conn(mainboard, r, c, direction::right)) {
        possible_shapes.push_back('L');
    }
    if ((conn & 0b0101) == 0b0101 && check_shape_conn(mainboard, r, c, direction::top) &&
        check_shape_conn(mainboard, r, c, direction::bottom)) {
        possible_shapes.push_back('|');
    }
    if ((conn & 0b1001) == 0b1001 && check_shape_conn(mainboard, r, c, direction::top) &&
        check_shape_conn(mainboard, r, c, direction::left)) {
        possible_shapes.push_back('J');
    }
    if ((conn & 0b0110) == 0b0110 && check_shape_conn(mainboard, r, c, direction::right) &&
        check_shape_conn(mainboard, r, c, direction::bottom)) {
        possible_shapes.push_back('F');
    }
    if ((conn & 0b1010) == 0b1010 && check_shape_conn(mainboard, r, c, direction::left) &&
        check_shape_conn(mainboard, r, c, direction::right)) {
        possible_shapes.push_back('-');
    }
    if ((conn & 0b1100) == 0b1100 && check_shape_conn(mainboard, r, c, direction::left) &&
        check_shape_conn(mainboard, r, c, direction::bottom)) {
        possible_shapes.push_back('7');
    }

    return possible_shapes;
}

vector<char> possible_shapes_from_dir(const vector<string>& mainboard, size_t r, size_t c, direction dir) {
    auto [conn, dotn] = calc_conn_dotn(mainboard, r, c);
    vector<char> possible_shapes;

    if ((conn & 0b0011) == 0b0011 && (dir == direction::bottom || dir == direction::left)) {
        possible_shapes.push_back('L');
    }
    if ((conn & 0b0101) == 0b0101 && (dir == direction::bottom || dir == direction::top)) {
        possible_shapes.push_back('|');
    }
    if ((conn & 0b1001) == 0b1001 && (dir == direction::bottom || dir == direction::right)) {
        possible_shapes.push_back('J');
    }
    if ((conn & 0b0110) == 0b0110 && (dir == direction::left || dir == direction::top)) {
        possible_shapes.push_back('F');
    }
    if ((conn & 0b1010) == 0b1010 && (dir == direction::left || dir == direction::right)) {
        possible_shapes.push_back('-');
    }
    if ((conn & 0b1100) == 0b1100 && (dir == direction::right || dir == direction::top)) {
        possible_shapes.push_back('7');
    }

    return possible_shapes;
}

vector<direction> next_dirs(const vector<string>& mainboard, size_t r, size_t c) {
    switch (mainboard[r][c]) {
    case '-': return {direction::left, direction::right};
    case '|': return {direction::top, direction::bottom};
    case 'L': return {direction::top, direction::right};
    case 'J': return {direction::top, direction::left};
    case 'F': return {direction::right, direction::bottom};
    case '7': return {direction::left, direction::bottom};
    }
    return {};
}

size_t count_traces(const vector<string>& mainboard) {
    size_t traces = 0;
    for (size_t i = 0; i < mainboard.size(); ++i) {
        for (size_t j = 0; j < mainboard.front().size(); ++j) {
            if (mainboard[i][j] != '#') {
                ++traces;
            }
        }
    }
    return traces;
}

void calc_print_ms(const vector<string>& mainboard) {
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

bool backtrack(vector<string>& mainboard, size_t steps, size_t traces, vector<vector<bool>>& visited, size_t r, size_t c) {
    if (steps == traces) {
        calc_print_ms(mainboard);
        return true;
    }

    visited[r][c] = true;

    for (auto dir : next_dirs(mainboard, r, c)) {
        auto nr = r + dir_delta[static_cast<uint8_t>(dir)][0];
        auto nc = c + dir_delta[static_cast<uint8_t>(dir)][1];

        if (visited[nr][nc])
            continue;
        if (mainboard[nr][nc] != '.') {
            if (backtrack(mainboard, steps + 1, traces, visited, nr, nc)) {
                return true;
            }
        } else {
            for (auto dc : possible_shapes_from_dir(mainboard, nr, nc, dir)) {
                mainboard[nr][nc] = dc;
                if (backtrack(mainboard, steps + 1, traces, visited, nr, nc)) {
                    return true;
                }
            }
            mainboard[nr][nc] = '.';
        }
    }

    visited[r][c] = false;
    return false;
}

void part1_2() {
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
    calc_print_ms(mainboard);
    // for (auto& s : mainboard) {
    //    println("{}", s);
    //}

    bool find_start = false;
    size_t sr       = 0;
    size_t sc       = 0;
    for (size_t i = 0; i < mainboard.size(); ++i) {
        for (size_t j = 0; j < mainboard.front().size(); ++j) {
            if (mainboard[i][j] != '#' && mainboard[i][j] != '.') {
                find_start = true;
                sr         = i;
                sc         = j;
                break;
            }
        }
        if (find_start)
            break;
    }

    vector<vector<bool>> visited(mainboard.size(), vector<bool>(mainboard.front().size(), false));
    // vector<vector<set<char>>> wrong_shape(mainboard.size(), vector<set<char>>(mainboard.front().size()));
    auto traces = count_traces(mainboard);
    backtrack(mainboard, 1, traces, visited, sr, sc);
    // for (auto& s : mainboard) {
    //    println("{}", s);
    //}
}

int main() {
    part1_2();
    return 0;
}

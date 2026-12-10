import std;
using namespace std;

size_t fewest_instructions(vector<string>& region, size_t sr, size_t sc) {
    queue<pair<size_t, size_t>> q;
    q.push({sr, sc});
    size_t inst    = 0;
    bool sheltered = false;
    while (!q.empty()) {
        auto n = q.size();
        for (size_t i = 0; i < n; ++i) {
            auto [r, c] = q.front();
            if (region[r][c] == 'S') {
                sheltered = true;
                break;
            }
            q.pop();
            region[r][c] = '#';
            // up,down,left,right
            array<pair<int, int>, 4> delta{{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}};
            for (auto [dr, dc] : delta) {
                auto nr = r + dr;
                auto nc = c + dc;
                if (nr >= region.size() || nc >= region.front().size()) {
                    continue;
                }
                if (region[nr][nc] == '#') {
                    continue;
                }
                q.push({nr, nc});
            }
        }
        if (sheltered) {
            break;
        }
        ++inst;

    }
    return inst;
}

void part1() {
    ifstream input{"input/10"};
    vector<vector<string>> region_vec;
    vector<string> region;
    for (string line; input.good();) {
        getline(input, line);
        if (line.empty() || input.eof()) {
            region_vec.push_back(region);
            region.clear();
        } else {
            region.push_back(line);
        }
    }

    vector<vector<pair<size_t, size_t>>> robot_coord;
    for (auto& reg : region_vec) {
        vector<pair<size_t, size_t>> tmp;
        for (size_t i = 0; i < reg.size(); ++i) {
            for (size_t j = 0; j < reg.front().size(); ++j) {
                if (reg[i][j] == '@') {
                    tmp.push_back({i, j});
                }
            }
        }
        robot_coord.push_back(tmp);
    }

    uint64_t res = 1;
    for (size_t i = 0; i < region_vec.size(); ++i) {
        uint64_t few_inst = 0;
        for (auto [sr, sc] : robot_coord[i]) {
            few_inst += fewest_instructions(region_vec[i], sr, sc);
        }
        println("{}", few_inst);
        res *= few_inst;
    }
    println("{}", res);
}

int main() {
    part1();
    return 0;
}

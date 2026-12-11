import std;
using namespace std;

size_t fewest_instructions(const vector<string>& region, size_t sr, size_t sc) {
    array<pair<int, int>, 4> delta{{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}};
    vector<string> visited = region;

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
            visited[r][c] = '#';
            // up,down,left,right
            for (auto [dr, dc] : delta) {
                auto nr = r + dr;
                auto nc = c + dc;
                if (nr >= region.size() || nc >= region.front().size() || visited[nr][nc] == '#') {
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

pair<size_t, size_t> get_shelter_coord(const vector<string>& region, size_t sr, size_t sc) {
    array<pair<int, int>, 4> delta{{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}};
    vector<string> visited = region;

    queue<pair<size_t, size_t>> q;
    q.push({sr, sc});
    pair<size_t, size_t> coord;
    bool sheltered = false;
    while (!q.empty()) {
        auto n = q.size();
        for (size_t i = 0; i < n; ++i) {
            auto [r, c] = q.front();
            if (region[r][c] == 'S') {
                coord     = {r, c};
                sheltered = true;
                break;
            }
            q.pop();
            visited[r][c] = '#';
            // up,down,left,right
            for (auto [dr, dc] : delta) {
                auto nr = r + dr;
                auto nc = c + dc;
                if (nr >= region.size() || nc >= region.front().size() || visited[nr][nc] == '#') {
                    continue;
                }
                q.push({nr, nc});
            }
        }
        if (sheltered) {
            break;
        }
    }
    return coord;
}

size_t sim_fewest_inst(const vector<string>& region, vector<pair<size_t, size_t>> robot_coord, vector<pair<size_t, size_t>> shelter_coord) {
    array<pair<int, int>, 4> delta{{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}};

    queue<vector<pair<size_t, size_t>>> q;
    q.push(robot_coord);

    bool all_done = false;
    set<vector<pair<size_t, size_t>>> visited;
    size_t steps = 0;
    while (!q.empty()) {
        auto n = q.size();

        for (size_t i = 0; i < n; ++i) {
            auto status = q.front();
            if (status == shelter_coord) {
                all_done = true;
                break;
            }
            q.pop();
            visited.insert(status);

            for (auto [dr, dc] : delta) {
                vector<pair<size_t, size_t>> tmp_status;
                for (auto [rr, rc] : status) {
                    auto nrr = rr + dr;
                    auto nrc = rc + dc;

                    if (nrr >= region.size() || nrc >= region.front().size() || region[nrr][nrc] == '#') {
                        tmp_status.push_back({rr, rc});
                    } else {
                        tmp_status.push_back({nrr, nrc});
                    }
                }
                if (!visited.contains(tmp_status)) {
                    q.push(tmp_status);
                }
            }
        }
        if (all_done) {
            break;
        }
        ++steps;
    }
    return steps;
}

void part2() {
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
    vector<vector<pair<size_t, size_t>>> shelter_coord;
    for (size_t i = 0; i < region_vec.size(); ++i) {
        vector<pair<size_t, size_t>> tmp;
        for (auto [sr, sc] : robot_coord[i]) {
            tmp.push_back(get_shelter_coord(region_vec[i], sr, sc));
        }
        shelter_coord.push_back(tmp);
    }

    uint64_t res = 1;
    for (size_t i = 0; i < region_vec.size(); ++i) {
        auto few = sim_fewest_inst(region_vec[i], robot_coord[i], shelter_coord[i]);
        println("{}", few);
        res *= few;
    }
    println("{}", res);
}

int main() {
    part1();
    part2();
    return 0;
}

import std;
using namespace std;
using namespace ranges::views;

vector<pair<int, int>> get_coord_from_3points(int d1, int d2, int d3);
bool isRectangle(const array<pair<int, int>, 4>& pts);
vector<pair<int, int>> get_coord_from_corner_dist(array<pair<int, int>, 4> corner_coords, array<int, 4> dists);

int bfs_shortest_dist(int start, int target, const map<int, set<int>>& matrix) {
    map<int, int> dist;
    // map<int, int> parent;
    queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (u == target)
            break;

        for (int v : matrix.at(u)) {
            if (!dist.contains(v)) {
                dist[v] = dist[u] + 1;
                // parent[v] = u;
                q.push(v);
            }
        }
    }

    if (!dist.contains(target))
        return numeric_limits<int>::max();

    return dist[target];
}

void part1() {
    ifstream input{"input/06"};
    map<int, set<int>> lights_matrix;

    for (string line; getline(input, line);) {
        auto dash_pos = line.find('-');
        int lhs;
        from_chars(line.data(), line.data() + dash_pos, lhs);

        auto rhs = string_view{line.begin() + dash_pos + 1, line.end()} | split(',') | views::transform([](auto&& subr) {
                       int n;
                       from_chars(subr.begin(), subr.end(), n);
                       return n;
                   }) |
                   ranges::to<vector<int>>();

        for (auto rn : rhs) {
            lights_matrix[lhs].insert(rn);
            lights_matrix[rn].insert(lhs);
        }
    }

    auto id_vec = lights_matrix | keys | ranges::to<vector<int>>();

    vector<int> corner_ids;
    for (auto& [id, conns] : lights_matrix) {
        if (conns.size() == 2) {
            corner_ids.push_back(id);
        }
    }

    // println("{}", corner_ids);

    /*
    map<int, vector<int>> to_corner_dists;
    for (auto id : lights_matrix | keys) {
        for (auto c : corner_ids) {
            to_corner_dists[id].push_back(bfs_shortest_dist(id, c, lights_matrix));
        }
    }
    */
    map<int, array<int, 4>> to_corner_dists;
    for (auto id : lights_matrix | keys) {
        for (int i = 0; i < 4; ++i) {
            to_corner_dists[id][i] = bfs_shortest_dist(id, corner_ids[i], lights_matrix);
        }
    }

    // println("{}", to_corner_dists);

    // the light in the middle of the grid, its distances to the four corner are same;
    for (auto& [id, dists] : to_corner_dists) {
        if (all_of(dists.begin(), dists.end(), [&dists](auto di) { return di == *(dists.begin()); })) {
            println("{}", id);
            break;
        }
    }

    // 求得四个角点的坐标，每个角点都有多个候选点
    auto cv0 = get_coord_from_3points(to_corner_dists[1][0], to_corner_dists[2][0], to_corner_dists[3][0]);
    auto cv1 = get_coord_from_3points(to_corner_dists[1][1], to_corner_dists[2][1], to_corner_dists[3][1]);
    auto cv2 = get_coord_from_3points(to_corner_dists[1][2], to_corner_dists[2][2], to_corner_dists[3][2]);
    auto cv3 = get_coord_from_3points(to_corner_dists[1][3], to_corner_dists[2][3], to_corner_dists[3][3]);

    println("{}", cv0);
    println("{}", cv1);
    println("{}", cv2);
    println("{}", cv3);

    // 从四个角点的候选坐标中，找到构成矩形的组合
    for (const auto& c0 : cv0) {
        for (const auto& c1 : cv1) {
            if (c0 == c1)
                continue;
            for (const auto& c2 : cv2) {
                if (c2 == c0 || c2 == c1)
                    continue;
                for (const auto& c3 : cv3) {
                    if (c3 == c2 || c3 == c1 || c3 == c0)
                        continue;

                    array<pair<int, int>, 4> quad{c0, c1, c2, c3};
                    if (isRectangle(quad)) {
                        auto p2026 = get_coord_from_corner_dist(quad, to_corner_dists[2026]);
                        println("{},{}", quad, p2026);
                        // all the same
                        // [(16, 62), (56, 70), (64, 30), (24, 22)],[(41, 52)]
                        // [(16, 62), (64, 62), (64, 30), (16, 30)],[(41, 52)]
                        // [(17, 63), (57, 69), (63, 29), (23, 23)],[(41, 52)]
                        // [(17, 63), (63, 63), (63, 29), (17, 29)],[(41, 52)]
                        // [(18, 64), (58, 68), (62, 28), (22, 24)],[(41, 52)]
                        // [(18, 64), (62, 64), (62, 28), (18, 28)],[(41, 52)]
                        // [(19, 65), (59, 67), (61, 27), (21, 25)],[(41, 52)]
                        // [(19, 65), (61, 65), (61, 27), (19, 27)],[(41, 52)]
                        // [(20, 66), (60, 66), (60, 26), (20, 26)],[(41, 52)]
                        // [(21, 67), (59, 67), (59, 25), (21, 25)],[(41, 52)]
                        // [(21, 67), (61, 65), (59, 25), (19, 27)],[(41, 52)]
                        // [(22, 68), (58, 68), (58, 24), (22, 24)],[(41, 52)]
                        // [(22, 68), (62, 64), (58, 24), (18, 28)],[(41, 52)]
                        // [(23, 69), (57, 69), (57, 23), (23, 23)],[(41, 52)]
                        // [(23, 69), (63, 63), (57, 23), (17, 29)],[(41, 52)]
                        // [(24, 70), (56, 70), (56, 22), (24, 22)],[(41, 52)]
                        // [(24, 70), (64, 62), (56, 22), (16, 30)],[(41, 52)]
                    }
                }
            }
        }
    }
}

// get X coord from p1, p2, p3 and d1,d2,d3;
// 已知点p1,p2,p3的坐标，以及p1,p2,p3到点X的距离，求得X的坐标
vector<pair<int, int>> get_coord_from_3points(int d1, int d2, int d3) {
    int x1 = 47, y1 = 30, x2 = 29, y2 = 59, x3 = 56, y3 = 35;

    vector<pair<int, int>> candinate;
    auto check = [&](int xx, int yx) {
        if (abs(x2 - xx) + abs(y2 - yx) == d2 && abs(x3 - xx) + abs(y3 - yx) == d3) {
            /*if (candinate.empty()) {
                candinate.push_back({xx, yx});
            }
            for (const auto& [xc, yc] : candinate) {
                if (!(xc == xx && yc == yx)) {
                    candinate.push_back({xx, yx});
                }
                }*/
            candinate.push_back({xx, yx});
        }
    };

    // 以p1为圆心，p1到X的曼哈顿距离画圆，所有整数点即为候选点，判断候选点到p2,p3的距离是否满足
    for (int x = x1 - d1; x <= x1 + d1; ++x) {
        int rem = d1 - abs(x1 - x);
        check(x, y1 - rem);
        if (rem != 0) {
            check(x, y1 + rem);
        }
    }

    return candinate;
}

// 判断是否是矩形
// 任意两点距离平方和，从大到小排序，短边相等，长边相等，对角线相等，满足勾股定理
bool isRectangle(const array<pair<int, int>, 4>& pts) {
    array<int, 6> d;

    size_t idx = 0;
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            auto [x1, y1] = pts[i];
            auto [x2, y2] = pts[j];
            d[idx++]      = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
        }
    }

    sort(d.begin(), d.end());
    return d[0] > 0 && d[0] == d[1] && d[2] == d[3] && d[4] == d[5] && d[0] + d[2] == d[4];
}

// 已知四个角点坐标，未知点到角点的曼哈顿距离，求得未知点的坐标
// 以一个角点和曼哈顿距离画圆，得到候选坐标，判断候选坐标到其他三个角点的距离是否满足
vector<pair<int, int>> get_coord_from_corner_dist(array<pair<int, int>, 4> corner_coords, array<int, 4> dists) {
    auto [cx0, cy0] = corner_coords[0];
    auto d0         = dists[0];
    vector<pair<int, int>> result;
    for (int x = cx0 - d0; x <= cx0 + d0; ++x) {
        int rem = d0 - abs(x - cx0);
        vector<pair<int, int>> yv{{x, cy0 + rem}};
        if (rem != 0)
            yv.push_back({x, cy0 - rem});

        for (const auto& cand : yv) {
            bool ok = true;
            for (int i = 1; i < 4; ++i) {
                auto [cx, cy] = cand;
                auto [ix, iy] = corner_coords[i];
                if (abs(cx - ix) + abs(cy - iy) != dists[i]) {
                    ok = false;
                    break;
                }
            }

            if (ok) {
                bool dup = false;
                for (const auto& r : result) {
                    if (r == cand) {
                        dup = true;
                        break;
                    }
                }
                if (!dup)
                    result.push_back(cand);
            }
        }
    }
    return result;
}

int main() {
    part1();
    return 0;
}

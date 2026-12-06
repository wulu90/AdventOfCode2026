import std;
using namespace std;
using namespace ranges::views;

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
    // println("{}", lights_matrix);
    auto id_vec = lights_matrix | keys | ranges::to<vector<int>>();
    // sort(id_vec.begin(), id_vec.end());
    // println("{}", id_vec);
    vector<int> corner_ids;
    for (auto& [id, conns] : lights_matrix) {
        if (conns.size() == 2) {
            corner_ids.push_back(id);
        }
    }

    map<int, set<int>> to_corner_dists;

    for (auto id : lights_matrix | keys) {
        for (auto c : corner_ids) {
            to_corner_dists[id].insert(bfs_shortest_dist(id, c, lights_matrix));
        }
    }
    // println("{}",to_corner_dists);

    // the light in the middle of the grid, its distances to the four corner are same;
    for (auto& [id, dists] : to_corner_dists) {
        if (dists.size() == 1) {
            println("{}", id);
            break;
        }
    }

    // println("{}", corner_ids);
}

int main() {
    part1();
    return 0;
}

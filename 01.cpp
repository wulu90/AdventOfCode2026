import std;

void part1_2() {
    std::ifstream input{"input/01"};

    std::map<int, int> id_count;

    for (int id; input >> id;) {
        ++id_count[id];
    }

    std::vector<std::pair<int, int>> id_count_vec;
    for (auto idc : id_count) {
        id_count_vec.push_back(idc);
    }

    std::sort(id_count_vec.begin(), id_count_vec.end(), [](auto& lhs, auto& rhs) { return lhs.second < rhs.second; });

    // std::println("{}", id_count_vec);

    std::println("{}", id_count_vec.rbegin()->first * (id_count_vec.rbegin() + 1)->first * (id_count_vec.rbegin() + 2)->first);
    std::println("{}", id_count_vec.begin()->first * (id_count_vec.begin() + 1)->first * (id_count_vec.begin() + 2)->first);
}

int main() {
    part1_2();
    return 0;
}

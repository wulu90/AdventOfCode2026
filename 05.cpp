import std;
using namespace std;

int num_replace(int num, char c1, char c2) {
    auto str = to_string(num);
    for (auto& c : str) {
        if (c == c1) {
            c = c2;
        }
    }
    return stoi(str);
}

void part1() {
    //[1->9] [5] [/3] [0->1] [oct] [9] [*7] [bksp] [*9]

    auto rep19 = [](int num) -> int { return num == 0 ? 9 : num_replace(num, '1', '9'); };

    auto rep01 = [](int num) -> int { return num == 0 ? 1 : num_replace(num, '0', '1'); };

    auto app5 = [](int num) -> int { return num == 0 ? 5 : num * 10 + 5; };
    auto app9 = [](int num) -> int { return num == 0 ? 9 : num * 10 + 9; };

    auto div3 = [](int num) -> int { return num / 3; };
    auto mul7 = [](int num) -> int { return num * 7; };
    auto mul9 = [](int num) -> int { return num * 9; };
    auto octn = [](int num) -> int {
        stringstream ss;
        ss << std::oct << num;
        return stoi(ss.str());
    };

    auto bksp = [](int num) -> int { return num < 10 ? 0 : num / 10; };

    vector<function<int(int)>> ops{rep19, app5, div3, rep01, octn, app9, mul7, bksp, mul9};

    set<int> num_reach{0};

    for (int i = 0; i < 3; ++i) {
        set<int> tmpset;
        for (auto n : num_reach) {
            for (auto lam : ops) {
                tmpset.insert(lam(n));
            }
        }
        num_reach = tmpset;
    }

    int res = 0;
    for (auto n : num_reach) {
        res += n;
    }
    println("{}", res);
}

void part2() {
    //[1->9] [5] [/3] [0->1] [oct] [9] [*7] [bksp] [*9]

    auto rep19 = [](int num) -> int { return num == 0 ? 9 : num_replace(num, '1', '9'); };

    auto rep01 = [](int num) -> int { return num == 0 ? 1 : num_replace(num, '0', '1'); };

    auto app5 = [](int num) -> int {
        /*
        if (num == 0) {
            return 5;
        } else {
            return num > 999 ? num : num * 10 + 5;
        }
        */

        return num == 0 ? 5 : num > 999 ? num : num * 10 + 5;
    };
    auto app9 = [](int num) -> int {
        if (num == 0) {
            return 9;
        } else {
            return num > 999 ? num : num * 10 + 9;
        }
    };

    auto div3 = [](int num) -> int { return num / 3; };
    auto mul7 = [](int num) -> int { return num * 7 > 9999 ? num : num * 7; };
    auto mul9 = [](int num) -> int { return num * 9 > 9999 ? num : num * 9; };
    auto octn = [](int num) -> int {
        stringstream ss;
        ss << std::oct << num;
        return ss.str().length() > 4 ? num : stoi(ss.str());
    };

    auto bksp = [](int num) -> int { return num < 10 ? 0 : num / 10; };

    vector<function<int(int)>> ops{rep19, app5, div3, rep01, octn, app9, mul7, bksp, mul9};

    set<int> num_reach{0};

    while (true) {
        set<int> tmpset;
        for (auto n : num_reach) {
            for (auto lam : ops) {
                tmpset.insert(lam(n));
            }
        }
        if (num_reach != tmpset) {
            num_reach = tmpset;
        } else {
            break;
        }
    }

    int res = 0;
    for (auto n : num_reach) {
        res += n;
    }
    println("{}", res);
}

int main() {
    part1();
    part2();
    return 0;
}

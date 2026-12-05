import std;
using namespace std;

void part1() {
    //[1->9] [5] [/3] [0->1] [oct] [9] [*7] [bksp] [*9]

    auto rep19 = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        if (num == 0) {
            return {"9", 9};
        } else {
            for (auto& c : str) {
                if (c == '1') {
                    c = '9';
                }
            }
            return {str, stoi(str)};
        }
    };

    auto rep01 = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        if (num == 0) {
            return {"1", 1};
        } else {
            for (auto& c : str) {
                if (c == '0') {
                    c = '1';
                }
            }
            return {str, stoi(str)};
        }
    };

    auto app5 = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        if (num == 0) {
            return {"5", 5};
        } else {
            return {str + "5", num * 10 + 5};
        }
    };

    auto app9 = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        if (num == 0) {
            return {"9", 9};
        } else {
            return {str + "9", num * 10 + 9};
        }
    };

    auto div3 = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        auto newnum     = num / 3;
        return {to_string(newnum), newnum};
    };

    auto mul7 = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        auto newnum     = num * 7;
        return {to_string(newnum), newnum};
    };

    auto mul9 = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        auto newnum     = num * 9;
        return {to_string(newnum), newnum};
    };

    auto octn = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        stringstream ss;
        ss << std::oct << num;
        return {ss.str(), stoi(ss.str())};
    };

    auto bksp = [](pair<string, int> value) -> pair<string, int> {
        auto [str, num] = value;
        if (str.length() == 1) {
            return {"0", 0};
        } else {
            str.pop_back();
            return {str, num / 10};
        }
    };

    vector<function<pair<string, int>(pair<string, int>)>> ops{rep19, app5, div3, rep01, octn, app9, mul7, bksp, mul9};

    set<int> num_reach{0};

    for (int i = 0; i < 3; ++i) {
        set<int> tmpset;
        for (auto n : num_reach) {
            for (auto lam : ops) {
                auto [newstr, newnum] = lam({to_string(n), n});
                tmpset.insert(newnum);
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

int main() {
    part1();
    return 0;
}

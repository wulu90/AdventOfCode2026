import std;
using namespace std;

bool is_square(const pair<size_t, size_t>& top_left, const pair<size_t, size_t>& top_right, const vector<string>& treemap) {
    size_t row = treemap.size();
    size_t col = treemap.begin()->size();

    auto delta = top_right.second - top_left.second;
    return top_left.first + delta < row && treemap[top_left.first + delta][top_left.second] == '#' &&
           treemap[top_right.first + delta][top_right.second] == '#';
}

size_t squares_at_top_left(const pair<size_t, size_t>& top_left, const vector<string>& treemap) {
    size_t col = treemap.begin()->size();
    size_t res = 0;
    for (size_t i = top_left.second + 1; i < col; ++i) {
        if (treemap[top_left.first][i] == '#' && is_square(top_left, {top_left.first, i}, treemap)) {
            // print("{}-{},", top_left, pair{top_left.first, i});
            ++res;
        }
    }
    return res;
}

void part1() {
    ifstream input{"input/03"};
    vector<string> treemap;
    for (string line; getline(input, line);) {
        treemap.push_back(line);
    }

    size_t square_num = 0;
    for (size_t i = 0; i < treemap.size(); ++i) {
        for (size_t j = 0; j < treemap.begin()->size(); ++j) {
            if (treemap[i][j] == '#') {
                square_num += squares_at_top_left({i, j}, treemap);
            }
        }
    }

    println("{}", square_num);
}

int main() {
    part1();
    return 0;
}

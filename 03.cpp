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

bool is_rotated_square(const pair<size_t, size_t>& left, const pair<size_t, size_t>& right, const vector<string>& treemap) {
    size_t row = treemap.size();
    size_t col = treemap.begin()->size();

    auto dr = right.first - left.first;
    auto dc = right.second - left.second;

    return left.first + dc < row && left.second - dr < col && treemap[left.first + dc][left.second - dr] == '#' && right.first + dc < row &&
           right.second - dr < col && treemap[right.first + dc][right.second - dr] == '#';
}

size_t squares_rotated_at_left(const pair<size_t, size_t>& left, const vector<string>& treemap) {
    size_t res = 0;
    for (size_t i = left.first; i < treemap.size(); ++i) {
        for (size_t j = left.second + 1; j < treemap.front().size(); ++j) {
            if (treemap[i][j] == '#' && is_rotated_square(left, {i, j}, treemap)) {
                ++res;
            }
        }
    }
    return res;
}

void part1_2() {
    ifstream input{"input/03"};
    vector<string> treemap;
    for (string line; getline(input, line);) {
        treemap.push_back(line);
    }

    size_t square_num         = 0;
    size_t square_rotated_num = 0;
    for (size_t i = 0; i < treemap.size(); ++i) {
        for (size_t j = 0; j < treemap.begin()->size(); ++j) {
            if (treemap[i][j] == '#') {
                square_num += squares_at_top_left({i, j}, treemap);
                square_rotated_num += squares_rotated_at_left({i, j}, treemap);
            }
        }
    }

    println("{}", square_num);
    println("{}", square_rotated_num);
}

int main() {
    part1_2();
    return 0;
}

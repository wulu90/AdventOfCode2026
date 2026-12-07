import std;
using namespace std;

struct instruction {
    string location;
    int x;
    int y;

    enum describe { at, from, between };

    describe desc;
    string from_loc;
    int fromx;
    int fromy;
    string between0;
    string between1;
};

instruction str_ins(const string& str) {
    instruction ins;
    ins.x = ins.y = ins.fromx = ins.fromy = 0;
    auto b0                               = str.find(' ');
    ins.location                          = str.substr(0, b0);
    size_t desc_pos                       = 0;
    if ((desc_pos = str.find("at")) != string::npos) {
        ins.desc    = instruction::at;
        auto comma  = str.find(',', desc_pos);
        auto num_p1 = str[desc_pos + 3] == '+' ? desc_pos + 4 : desc_pos + 3;
        auto num_p2 = str[comma + 1] == '+' ? comma + 2 : comma + 1;
        from_chars(str.data() + num_p1, str.data() + comma, ins.x);
        from_chars(str.data() + num_p2, str.data() + str.length(), ins.y);
    } else if ((desc_pos = str.find("from")) != string::npos) {
        ins.desc     = instruction::from;
        ins.from_loc = str.substr(desc_pos + 5);
        auto comma   = str.find(',', b0);
        auto num_p1  = str[b0 + 4] == '+' ? b0 + 5 : b0 + 4;
        auto num_p2  = str[comma + 1] == '+' ? comma + 2 : comma + 1;
        from_chars(str.data() + num_p1, str.data() + comma, ins.fromx);
        from_chars(str.data() + num_p2, str.data() + desc_pos - 1, ins.fromy);
    } else {
        ins.desc     = instruction::between;
        desc_pos     = str.find("between");
        auto andpos  = str.find("and", desc_pos);
        ins.between0 = str.substr(desc_pos + 8, andpos - 1 - (desc_pos + 8));
        ins.between1 = str.substr(andpos + 4);
    }
    return ins;
}

void part1() {
    ifstream input{"input/07"};
    map<string, pair<int, int>> location_map;
    vector<instruction> instruction_vec;
    for (string line; getline(input, line);) {
        instruction_vec.push_back(str_ins(line));
    }
    /*
    for (const auto& ins : instruction_vec) {
        println("{},{},{},{},{},{},{},{}", ins.location, ins.x, ins.y, ins.fromx, ins.fromy, ins.from_loc, ins.between0, ins.between1);
    }
    */
    while (true) {
        if (location_map.contains("SHOVEL")) {
            println("{}", location_map["SHOVEL"]);
            break;
        }

        for (const auto& ins : instruction_vec) {
            if (location_map.contains(ins.location)) {
                continue;
            }
            switch (ins.desc) {
            case instruction::at:
                location_map[ins.location] = {ins.x, ins.y};
                break;
            case instruction::from:
                if (location_map.contains(ins.from_loc)) {
                    location_map[ins.location] = {location_map[ins.from_loc].first + ins.fromx,
                                                  location_map[ins.from_loc].second + ins.fromy};
                }
                break;
            case instruction::between:
                if (location_map.contains(ins.between0) && location_map.contains(ins.between1)) {
                    location_map[ins.location] = {(location_map[ins.between0].first + location_map[ins.between1].first) / 2,
                                                  (location_map[ins.between0].second + location_map[ins.between1].second) / 2};
                }
                break;
            }
        }
    }
}

int main() {
    part1();
    return 0;
}

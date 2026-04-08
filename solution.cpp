#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <set>

using namespace std;

struct Student {
    string name;
    char gender;
    int cls;
    int scores[9];
    int sum;
    int avg;
    int id;
};

vector<Student> students;
unordered_map<string, int> name_to_id;

struct CompareStudent {
    bool operator()(int id1, int id2) const {
        const Student& a = students[id1];
        const Student& b = students[id2];
        if (a.avg != b.avg) return a.avg > b.avg;
        for (int i = 0; i < 9; ++i) {
            if (a.scores[i] != b.scores[i]) return a.scores[i] > b.scores[i];
        }
        return a.name < b.name;
    }
};

set<int, CompareStudent> active_set;
vector<int> current_list;
vector<int> current_rank;
bool started = false;

void flush_leaderboard() {
    current_list.clear();
    current_list.reserve(students.size());
    int rank = 1;
    for (int id : active_set) {
        current_list.push_back(id);
        current_rank[id] = rank++;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    string op;
    while (cin >> op) {
        if (op == "ADD") {
            string name;
            char gender;
            int cls;
            int scores[9];
            cin >> name >> gender >> cls;
            for (int i = 0; i < 9; ++i) cin >> scores[i];

            if (started) {
                cout << "[Error]Cannot add student now.\n";
            } else {
                if (name_to_id.count(name)) {
                    cout << "[Error]Add failed.\n";
                } else {
                    int id = students.size();
                    name_to_id[name] = id;
                    Student s;
                    s.name = name;
                    s.gender = gender;
                    s.cls = cls;
                    s.sum = 0;
                    for (int i = 0; i < 9; ++i) {
                        s.scores[i] = scores[i];
                        s.sum += scores[i];
                    }
                    s.avg = s.sum / 9;
                    s.id = id;
                    students.push_back(s);
                }
            }
        } else if (op == "START") {
            started = true;
            current_rank.assign(students.size(), 0);
            for (int i = 0; i < students.size(); ++i) {
                active_set.insert(i);
            }
            flush_leaderboard();
        } else if (op == "UPDATE") {
            string name;
            int code, score;
            cin >> name >> code >> score;
            if (!name_to_id.count(name)) {
                cout << "[Error]Update failed.\n";
            } else {
                int id = name_to_id[name];
                active_set.erase(id);
                students[id].sum -= students[id].scores[code];
                students[id].scores[code] = score;
                students[id].sum += score;
                students[id].avg = students[id].sum / 9;
                active_set.insert(id);
            }
        } else if (op == "FLUSH") {
            flush_leaderboard();
        } else if (op == "PRINTLIST") {
            for (int i = 0; i < current_list.size(); ++i) {
                int id = current_list[i];
                const Student& s = students[id];
                cout << (i + 1) << " " << s.name << " "
                     << (s.gender == 'M' ? "male" : "female") << " "
                     << s.cls << " " << s.avg << "\n";
            }
        } else if (op == "QUERY") {
            string name;
            cin >> name;
            if (!name_to_id.count(name)) {
                cout << "[Error]Query failed.\n";
            } else {
                int id = name_to_id[name];
                cout << "STUDENT " << name << " NOW AT RANKING " << current_rank[id] << "\n";
            }
        } else if (op == "END") {
            break;
        }
    }
    return 0;
}

#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
#include <regex>
#include <set>
#include <sstream>

using namespace std;

struct CommandType {
  string operation;
  int A, B;
  string raw;
};

vector<CommandType> v_commands;
ifstream fin("./inputs/day05.in");

int append(int a, int b) {
  int r = a * 10 + b;
  return r <= 9999 ? r : a;
}

int multiply(int a, int b) {
  int r = a * b;
  return r <= 9999 ? r : a;
}

int divide(int a, int b) {
  int r = a / b;
  return r <= 9999 ? r : a;
}

int bksp(int a) {
  int r = a / 10;
  return r <= 9999 ? r : a;
}

int replace(int a, int x, int y) {
  string s = to_string(a);
  replace(s.begin(), s.end(), '0' + x, '0' + y);

  int r = stoi(s);
  return r <= 9999 ? r : a;
}

int to_octal(int a) {
  stringstream ss;
  ss << std::oct << a;

  int r = stoi(ss.str());
  return r <= 9999 ? r : a;
}

CommandType parse_command(string command) {
  vector<int> digits;
  regex integer_regex(R"(\d)");

  for (sregex_iterator it(command.begin(), command.end(), integer_regex), end;
       it != end; ++it) {
    digits.push_back(stoi(it->str()));
  }

  if (command.find("*") != string::npos) {
    return {"*", digits[0], 0, command};
  } else if (command.find("/") != string::npos) {
    return {"/", digits[0], 0, command};
  } else if (command.find("->") != string::npos) {
    return {"->", digits[0], digits[1], command};
  } else if (command.find("oct") != string::npos) {
    return {"oct", 0, 0, command};
  } else if (command.find("bksp") != string::npos) {
    return {"bksp", 0, 0, command};
  }

  return {"?", digits[0], 0, command};
}

void input() {
  string commands;
  while (fin >> commands) {
    v_commands.push_back(parse_command(commands));
  }
}

void solve() {
  pair<int, int> u, v;
  queue<pair<int, int>> q;
  set<int> part1, part2;

  u = {0, 0};
  q.push({0, 0});
  pair<int, int> node; // presses, result
  while (!q.empty()) {
    u = q.front();
    q.pop();

    for (auto cmd : v_commands) {
      int press = u.first;
      int result = u.second;

      if (cmd.operation == "*") {
        result = multiply(result, cmd.A);
      } else if (cmd.operation == "/") {
        result = divide(result, cmd.A);
      } else if (cmd.operation == "->") {
        result = replace(result, cmd.A, cmd.B);
      } else if (cmd.operation == "oct") {
        result = to_octal(result);
      } else if (cmd.operation == "bksp") {
        result = bksp(result);
      } else if (cmd.operation == "?") {
        result = append(result, cmd.A);
      }

      if (result < 10000 && part2.count(result) == 0) {
        if (press + 1 <= 3)
          part1.insert(result);

        v = {press + 1, result};
        part2.insert(result);
        q.push(v);
      }
    }
  }

  cout << accumulate(part1.begin(), part1.end(), 0) << endl;
  cout << accumulate(part2.begin(), part2.end(), 0) << endl;
}

int main() {
  input();
  solve();

  return 0;
}

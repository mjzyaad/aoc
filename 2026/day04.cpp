#include <iostream>
#include <fstream>
#include <algorithm>
#include <set>

using namespace std;

ifstream fin("./inputs/day04.in");

int solve(string barcode) {
  set<char> cache[barcode.length()];
  bool ok = true;

  for (int instruction_length = 1; instruction_length <= barcode.length(); instruction_length++) {
    for (int i = 0; i < instruction_length; i++) {
      cache[i].clear();
    }

    ok = true;
    for (int i = 0; i < barcode.length() && ok; i++) {
      char current_instruction = barcode[i];

      if (current_instruction != '?') {
        int repeatable_position = (i % instruction_length);
        cache[repeatable_position].insert(current_instruction);

        if (cache[repeatable_position].size() > 1) {
          ok = false;
        }
      }
    }

    if (ok) {
      return instruction_length;
    }
  }

  return 0;
}

int main() {
  string barcode, single_barcode;
  int part1 = 0, part2 = 0;

  while (fin >> barcode) {
    part1 += solve(barcode);
    single_barcode += barcode;
  }
  part2 = solve(single_barcode);

  printf("Part 1: %d\n", part1);
  printf("Part 2: %d\n", part2);

  return 0;
}
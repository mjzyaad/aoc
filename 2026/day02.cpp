#include <iostream>
#include <fstream>

using namespace std;

#define t(c) c - 'a'
#define r(i) 'a' + i

ifstream fin("./inputs/day02.in");
string program = "vvvvvv";
int dist[26][26];
string s = "roygbvroygbv";

int steps(string program)
{
    int steps_count = program[0] == 'r' ? 6 : s.find(program[0]);
    for (int i = 1; i < program.length(); i++)
    {
        int from = t(program[i - 1]);
        int to = t(program[i]);

        steps_count += dist[from][to];
    }

    return steps_count;
}

int main()
{
    //  Pre-process
    for (int i = 0; i < 6; i++)
    {
        for (int j = i + 1; j < 12; j++)
        {
            dist[t(s[i])][t(s[j])] = j - i;
            if (s[i] == s[j])
                break;
        }
    }

    fin >> program;
    cout << steps(program) << endl;

    //  part 2
    string b = "rvbgyo"; //  transform in this pattern and the calculate steps
    string program2 = "";
    for (char c : b)
    {
        int f = count(program.begin(), program.end(), c);
        program2.append(f, c);
    }
    cout << steps(program2) << endl;

    return 0;
}
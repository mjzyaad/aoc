#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

ifstream fin("./inputs/day03.in");
vector<string> m;

int in_square(int i, int j, int rows, int cols) {
    return i >= 0 && i < rows && j >= 0 && j < cols;
}

int is_square(int i, int j, int rows, int cols, int delta_row, int delta_col) {
    if (m[i][j] != '#')
        return 0;

    int i_top_right = i + delta_row, j_top_right = j + delta_col,
        i_bottom_left = i + delta_col, j_bottom_left = j - delta_row,
        i_bottom_right = i_top_right + delta_col, j_bottom_right = j_top_right - delta_row;

    return in_square(i_top_right, j_top_right, rows, cols) &&
           in_square(i_bottom_left, j_bottom_left, rows, cols) &&
           in_square(i_bottom_right, j_bottom_right, rows, cols) &&
           (m[i_top_right][j_top_right] == '#') &&     // top right corner
           (m[i_bottom_left][j_bottom_left] == '#') && // bottom left
           (m[i_bottom_right][j_bottom_right] == '#')  // bottom right
        ;
}

int main() {
    string s;
    while (fin >> s)
        m.push_back(s);

    int rows = m.size();
    int cols = m[0].length();
    int square_count = 0;
    int square_count2 = 0;

    // for (int square_size = 1; square_size < rows; square_size++) {
    //     for (int i = 0; i < rows; i++) {
    //         for (int j = 0; j < cols; j++) {
    //             if (m[i][j] == '#') {
    //                 square_count += is_square(i, j, rows, cols, square_size);
    //             }
    //         }
    //     }
    // }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            for (int i2 = i; i2 < rows; i2++) {
                for (int j2 = j + 1; j2 < cols; j2++) {
                    if (m[i][j] == '#' && m[i2][j2] == '#') {
                        int delta_row = i2 - i;
                        int delta_col = j2 - j;

                        //  part 1
                        if (delta_row == 0) {
                            square_count += is_square(i, j, rows, cols, delta_row, delta_col);
                        }

                        //  part 2
                        square_count2 += is_square(i, j, rows, cols, delta_row, delta_col);
                    }
                }
            }
        }
    }

    printf("Part 1: %d\n", square_count);
    printf("Part 2: %d\n", square_count2);

    return 0;
}
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#define MAT_SIZE 1010

using namespace std;

int main() {
    string file_path = "day3.txt";
    ifstream file(file_path);
    if (!file) {
        cerr << "Couldn't open data file" << endl;
        return 1;
    }

    int** matrix = new int*[MAT_SIZE];
    for (int i = 0; i < MAT_SIZE; ++i) {
        matrix[i] = new int[MAT_SIZE]();
    }
    vector<bool> overlaps;
    overlaps.push_back(true);
    string line;
    while (getline(file, line)) {
        int id, x, y, w, h;
        sscanf(line.c_str(), "#%d @ %d,%d: %dx%d", &id, &x, &y, &w, &h);

        if (x + w >= MAT_SIZE || y + h >= MAT_SIZE) {
            cout << "Matrix too small: " << x+w << " " << y+h << endl;
            continue;
        }
        
        bool is_ov = false;
        for (int i = x; i < x+w; ++i) for (int j = y; j < y+h; ++j) if (matrix[i][j] == 0) {
            matrix[i][j] = id;
        } else {
            is_ov = true;
            if (matrix[i][j] != -1) overlaps[matrix[i][j]] = true;
            matrix[i][j] = -1;
        }
        overlaps.push_back(is_ov);
    }

    int ct = 0;
    for (int i = 0; i < MAT_SIZE; ++i) for (int j = 0; j < MAT_SIZE; ++j) if (matrix[i][j] == -1) ct++;
    cout << ct << endl;

    for (int i = 0; i < overlaps.size(); ++i) if (!overlaps[i]) cout << i << endl;

    for (int i = 0; i < MAT_SIZE; ++i) delete[] matrix[i];
    delete[] matrix;

    file.close();
    return 0;
}   
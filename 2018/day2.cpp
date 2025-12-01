#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::string file_path = "../2018/day2.txt";
    const int n_line = 250, word_size = 26, a = 97;

    std::ifstream file(file_path);
    if (!file) {
        std::cerr << "Couldn't open data file" << std::endl;
        return 1;
    }

    int letters[26], count2 = 0, count3 = 0;

    int n = 0;
    std::string line;
    while (std::getline(file, line)) {
        for (int i = 0; i < 26; ++i) {
            letters[i] = 0;
        }
        for (int i = 0; i < word_size; ++i) {
            ++letters[line[i] - a];
        }
        bool plus2 = false, plus3 = false;
        for (int i = 0; i < 26; ++i) {
            if (letters[i] == 2) { plus2 = true; }
            else if (letters[i] == 3) { plus3 = true; }
        }
        if (plus2) { ++count2; }
        if (plus3) { ++count3; }
        ++n;
    }

    file.close();
    if (n != n_line) {
        std::cerr << "File has wrong number of lines" << std::endl;
        return 2;
    }

    int checksum = count2 * count3;

    std::cout << "The checksum is : " << checksum << std::endl;

    return 0;
}
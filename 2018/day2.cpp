#include <iostream>
#include <fstream>
#include <string>
#include <vector>

void part1(std::ifstream &file) {
    const int word_size = 26;
    int letters[26], count2 = 0, count3 = 0;

    int n = 0;
    std::string line;
    while (std::getline(file, line)) {
        for (int i = 0; i < 26; ++i) {
            letters[i] = 0;
        }
        for (int i = 0; i < word_size; ++i) {
            ++letters[line[i] - 'a'];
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

    int checksum = count2 * count3;

    std::cout << "The checksum is : " << checksum << std::endl;
}

void part2(std::ifstream &file) {
    std::vector<std::string> ids;
    std::string line;
    while (std::getline(file, line)) {
        ids.push_back(line);
    }

    std::vector<std::pair<int, int>> clean_pairs;
    std::vector<std::pair<int, int>> dirty_pairs;
    for (int i = 0; i < ids.size(); ++i) for (int j = i+1; j < ids.size(); ++j) {
        clean_pairs.push_back(std::pair(i, j));
    }

    for (int i = 0; i < ids[0].size(); i++) {
        for (int j = dirty_pairs.size()-1; j >= 0; --j) {
            if (ids[dirty_pairs[j].first][i] != ids[dirty_pairs[j].second][i]) {
                dirty_pairs.erase(dirty_pairs.begin() + j);
            }
        }
        for (int j = clean_pairs.size()-1; j >= 0; --j) {
            if (ids[clean_pairs[j].first][i] != ids[clean_pairs[j].second][i]) {
                dirty_pairs.push_back(clean_pairs[j]);
                clean_pairs.erase(clean_pairs.begin() + j);
            }
        }
    }
    
    std::cout << ids[dirty_pairs[0].first] << std::endl << ids[dirty_pairs[0].second] << std::endl;
}

int main() {
    std::string file_path = "day2.txt";
    std::ifstream file(file_path);
    if (!file) {
        std::cerr << "Couldn't open data file" << std::endl;
        return 1;
    }

    part2(file);
    
    file.close();
    return 0;
}
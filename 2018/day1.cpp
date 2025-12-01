#include <iostream>
#include <fstream>
#include <string>

int main() {
    std::string file_path = "../2018/day1.txt";
    const int n_line = 1012, max_freq = 500000;

    std::ifstream file(file_path);
    if (!file) {
        std::cerr << "Couldn't open data file" << std::endl;
        return 1;
    }

    int counter = 0, n = 0, vals[n_line];

    std::string line;
    while (std::getline(file, line)) {
        vals[n] = std::stoi(line);
        counter += vals[n];
        ++n;
    }

    if (n != n_line) {
        std::cerr << "File has wrong number of lines" << std::endl;
        return 2;
    }

    file.close();
    std::cout << "Counter returned : " << counter << std::endl;

    int frequencies[max_freq];
    frequencies[0] = 0;
    bool breaking = false;
    int i = 0;
    while (i < max_freq) {
        frequencies[i+1] = frequencies[i] + vals[i % n_line];
        //std::cout << "." << frequencies[i+1] << "." << std::endl;
        for (int j = 0; j < i+1; ++j) {
            if (frequencies[j] == frequencies[i+1]) {
                std::cout << "Value repeating found : " << frequencies[j] << std::endl;
                breaking = true;
                break;
            }
        }
        if (breaking) {
            break;
        }
        ++i;
        if (i == max_freq) {
            std::cout << "No value repeating found :(" << std::endl;
            break;
        }
    }

    return 0;
}
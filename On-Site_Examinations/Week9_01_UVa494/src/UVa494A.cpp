#include <cctype>
#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        int count = 0;
        bool inWord = false;
        for (int i = 0; i < static_cast<int>(line.length()); i++) {
            if (isalpha(static_cast<unsigned char>(line[i]))) {
                if (!inWord) {
                    count++;
                    inWord = true;
                }
            } else {
                inWord = false;
            }
        }
        cout << count << endl;
    }
    return 0;
}

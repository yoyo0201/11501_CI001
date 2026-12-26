#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        for (int i = 0; i < static_cast<int>(line.length()); i++) {
            if (line[i] == '\r')
                continue;
            char c = static_cast<char>(line[i] - 7);
            cout << c;
        }
        cout << endl;
    }
    return 0;
}

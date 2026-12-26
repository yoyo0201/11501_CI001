#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    bool open = true;
    while (getline(cin, line)) {
        for (int i = 0; i < static_cast<int>(line.length()); i++) {
            if (line[i] == '\r')
                continue;
            if (line[i] == '"') {
                if (open) {
                    cout << "``";
                } else {
                    cout << "''";
                }
                open = !open;
            } else {
                cout << line[i];
            }
        }
        cout << endl;
    }
    return 0;
}

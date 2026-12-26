#include <iostream>
#include <string>
using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        for (int i = 0; i <= line.length(); i++) {
            char c;
            c = line[i];
            c = c - 7;
            cout << c;
        }
        cout << endl;
    }
    return 0;
}
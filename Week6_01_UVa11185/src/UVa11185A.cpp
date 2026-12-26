#include <iostream>
#include <vector>
using namespace std;

int main() {
    long long a;
    while (cin >> a && a >= 0) {
        if (a == 0) {
            cout << 0 << endl;
            continue;
        }
        vector<int> digits;
        while (a > 0) {
            digits.push_back(a % 3);
            a /= 3;
        }
        for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--) {
            cout << digits[i];
        }
        cout << endl;
    }
    return 0;
}

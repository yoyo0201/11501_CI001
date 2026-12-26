#include <cctype>
#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    if (!(cin >> n))
        return 0;
    string line;
    getline(cin, line);

    int cnt[26] = {0};
    int maxCnt = 0;
    for (int t = 0; t < n; t++) {
        getline(cin, line);
        for (int i = 0; i < static_cast<int>(line.length()); i++) {
            unsigned char ch = static_cast<unsigned char>(line[i]);
            if (isalpha(ch)) {
                int idx = toupper(ch) - 'A';
                cnt[idx]++;
                if (cnt[idx] > maxCnt) {
                    maxCnt = cnt[idx];
                }
            }
        }
    }

    for (int f = maxCnt; f >= 1; f--) {
        for (int k = 0; k < 26; k++) {
            if (cnt[k] == f) {
                cout << static_cast<char>('A' + k) << " " << f << endl;
            }
        }
    }
    return 0;
}

#include <iostream>
using namespace std;

int main() {
    int a, b;
    while (cin >> a >> b) {
        if (a == 0 && b == 0)
            break;
        int c = 0;
        for (int i = 1; i <= 320; i++) {
            int is = i * i;
            if (is > b)
                break;
            if (is >= a)
                c++;
        }
        cout << c << endl;
    }
    return 0;
}

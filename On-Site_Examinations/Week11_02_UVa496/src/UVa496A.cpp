#include <iostream>
#include <set>
#include <sstream>
#include <string>
using namespace std;

int main() {
    string lineA, lineB;
    while (getline(cin, lineA) && getline(cin, lineB)) {
        set<int> A, B;
        int x;
        stringstream ssA(lineA), ssB(lineB);
        while (ssA >> x)
            A.insert(x);
        while (ssB >> x)
            B.insert(x);

        int common = 0;
        for (int v : A) {
            if (B.count(v))
                common++;
        }

        if (common == static_cast<int>(A.size()) && common == static_cast<int>(B.size()))
            cout << "A equals B" << endl;
        else if (common == static_cast<int>(A.size()))
            cout << "A is a proper subset of B" << endl;
        else if (common == static_cast<int>(B.size()))
            cout << "B is a proper subset of A" << endl;
        else if (common == 0)
            cout << "A and B are disjoint" << endl;
        else
            cout << "I'm confused!" << endl;
    }
    return 0;
}

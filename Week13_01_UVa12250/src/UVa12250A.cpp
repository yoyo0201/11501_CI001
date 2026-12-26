#include <iostream>
#include <string>
using namespace std;

int main() {
    int a = 1;
    string s;
    while (cin >> s) {
        if (s == "#")
            break;
        if (s == "HELLO") {
            cout << "Case " << a << ": ENGLISH" << endl;
            a++;
        }
        else if (s == "HOLA") {
            cout << "Case " << a << ": SPANISH" << endl;
            a++;
        }
        else if (s == "HALLO") {
            cout << "Case " << a << ": GERMAN" << endl;
            a++;
        }
        else if (s == "BONJOUR") {
            cout << "Case " << a << ": FRENCH" << endl;
            a++;
        }
        else if (s == "CIAO") {
            cout << "Case " << a << ": ITALIAN" << endl;
            a++;
        }
        else if (s == "ZDRAVSTVUJTE") {
            cout << "Case " << a << ": RUSSIAN" << endl;
            a++;
        }
        else{
            cout << "Case " << a << ": UNKNOWN" << endl;
            a++;
        }

    }

    return 0;
}
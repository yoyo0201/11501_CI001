#include <iostream>
#include <map>
#include <string>
using namespace std;
int main() {
	map<string, string> map;
	while (true) {
		string a,b;
		cin >> a;
		if (map.count(a) > 0) {
			cout << map[a] << endl;
			break;
		}
		cin >> b;
		map[b] = a;
	}
	string c;
	while (cin >> c) {
		if (map.count(c) > 0)
			cout << map[c] << endl;
		else
			cout << "eh" << endl;
	}

	return 0;
}
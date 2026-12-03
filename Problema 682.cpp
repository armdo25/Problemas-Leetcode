#include <stack>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    int calPoints(vector<string>& operations) {
        stack<int> puntos;

        for (const string& op : operations) {
            if (op == "C") {
                puntos.pop();
            } else if (op == "D") {
                puntos.push(2 * puntos.top());
            } else if (op == "+") {
                int ultimo = puntos.top();
                puntos.pop();
                int anterior = puntos.top();

                puntos.push(ultimo);
                puntos.push(anterior + ultimo);
            } else {
                puntos.push(stoi(op));
            }
        }

        int total = 0;
        while (!puntos.empty()) {
            total += puntos.top();
            puntos.pop();
        }

        return total;
    }
};


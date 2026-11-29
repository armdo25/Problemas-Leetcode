#include <vector>
using namespace std;

class Solution {
public:
    int heightChecker(vector<int>& heights) {
        vector<int> ordenadas = heights;
        int n = ordenadas.size();

        for (int i = 1; i < n; i++) {
            int actual = ordenadas[i];
            int j = i - 1;

            while (j >= 0 && ordenadas[j] > actual) {
                ordenadas[j + 1] = ordenadas[j];
                j--;
            }

            ordenadas[j + 1] = actual;
        }

        int cambios = 0;
        for (int i = 0; i < n; i++) {
            if (heights[i] != ordenadas[i]) {
                cambios++;
            }
        }

        return cambios;
    }
};

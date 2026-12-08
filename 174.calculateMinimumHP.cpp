#include "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	int negInf32 = INT32_MIN / 4;
public:
	int calculateMinimumHP(vector<vector<int>> &dungeon);
};

int Solution::calculateMinimumHP(vector<vector<int>> &dungeon) {
	int rows = dungeon.size();
	int cols = dungeon[0].size();

	vector<int> cur(cols+1, negInf32);
	vector<int> nxt(cols+1, negInf32);

	cur[cols] = 0;

	for (int r = rows-1; r >= 0; --r) {
		for (int c = cols-1; c >= 0; --c) {
			int to = max(cur[c+1], nxt[c]);
			cur[c] = min(to + dungeon[r][c], 0);
		}
		cur[cols] = negInf32;
		swap(cur, nxt);
	}

	return (-nxt[0]) + 1;
}

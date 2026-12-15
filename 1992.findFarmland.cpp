#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	vector<vector<int>> findFarmland(vector<vector<int>> &land);
};

vector<vector<int>> Solution::findFarmland(vector<vector<int>> &land) {
	int rows = land.size();
	int cols = land[0].size();

	vector<int> jump(cols);
	vector<int> jmpCnt(cols, 0);

	vector<vector<int>> ans;

	for (int r = 0; r < rows; ++r) {
		int c = 0;
		while (c < cols) {
			if (jmpCnt[c]) {
				--jmpCnt[c];
				c = jump[c];
				continue;
			}

			if (c < cols && land[r][c] == 0) {
				++c;
				continue;
			}

			int eR = r+1;
			while (eR < rows && land[eR][c] == 1) {
				++eR;
			}
			--eR;

			int eC = c+1;
			while (eC < cols && land[r][eC] == 1) {
				++eC;
			}
			--eC;

			ans.push_back({r, c, eR, eC});

			jmpCnt[c] = eR - r;
			jump[c] = eC+1;

			c = eC+1;
		}
	}

	return ans;
}

#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int countPyramids(vector<vector<int>> &grid);
};

int Solution::countPyramids(vector<vector<int>> &grid) {
	int rows = grid.size();
	int cols = grid[0].size();

	vector<vector<int>> continueStart(rows, vector<int>(cols));
	for (int r = 0; r < rows; ++r) {
		int start = 0;
		for (int c = 0; c < cols; ++c) {
			start = (grid[r][c] == 0) ? c+1 : start;
			continueStart[r][c] = start;
		}
	}

	int cnt = 0;
	for (int ic = 0; ic < cols; ++ic) {
		int pyramidCount = 0;
		for (int r = 0, c = ic; r < rows; ++r, c = (c+1)%cols) {
			int len = c - continueStart[r][c];
			if (len < 0) {
				pyramidCount = 0;
				continue;
			}
			pyramidCount = min(pyramidCount, len/2);
			cnt += pyramidCount;
			++pyramidCount;
		}
		pyramidCount = 0;
		for (int r = rows-1, c = ic; r >= 0; --r, c = (c+1)%cols) {
			int len = c - continueStart[r][c];
			if (len < 0) {
				pyramidCount = 0;
				continue;
			}
			pyramidCount = min(pyramidCount, len/2);
			cnt += pyramidCount;
			++pyramidCount;
		}
	}

	return cnt;
}

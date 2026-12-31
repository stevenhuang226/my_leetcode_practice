#include "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	int mxExp = 1e5 + 8;
public:
	int findCenter(vector<vector<int>> &edges);
};

int Solution::findCenter(vector<vector<int>> &edges) {
	int nums[4];
	nums[0] = edges[0][0];
	nums[1] = edges[0][1];
	nums[2] = edges[1][0];
	nums[3] = edges[1][1];

	for (int i = 1; i < 4; ++i) {
		if (nums[0] == nums[i]) {
			return nums[0];
		}
	}
	for (int i = 0; i < 3; ++i) {
		if (nums[3] == nums[i]) {
			return nums[3];
		}
	}
	return nums[1];
}

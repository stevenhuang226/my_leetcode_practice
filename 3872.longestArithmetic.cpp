#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int longestArithmetic(vector<int> &nums);
};

int Solution::longestArithmetic(vector<int> &nums) {
	int size = nums.size();

	vector<int> mxStart(size);
	vector<int> mxEnd(size);

	mxStart[size-1] = 1;
	mxStart[size-2] = 2;

	mxEnd[0] = 1;
	mxEnd[1] = 2;

	int ans = 0;
	for (int i = 2; i < size; ++i) {
		if (nums[i] - nums[i-1] == nums[i-1] - nums[i-2]) {
			mxEnd[i] = mxEnd[i-1] + 1;
		} else {
			mxEnd[i] = 2;
		}

		ans = max(ans, mxEnd[i] + 1);
	}

	for (int i = size-3; i >= 0; --i) {
		if (nums[i+2] - nums[i+1] == nums[i+1] - nums[i]) {
			mxStart[i] = mxStart[i+1] + 1;
		} else {
			mxStart[i] = 2;
		}
	}

	ans = max(ans, mxStart[0] + 1);
	ans = max(ans, mxStart[1] + 1);

	for (int i = 1; i < size-1; ++i) {
		int d2 = nums[i+1] - nums[i-1];

		int L = 1, R = 1;
		if (i-2 >= 0 && d2 == (nums[i-1] - nums[i-2]) * 2) {
			L = mxEnd[i-1];
		}
		if (i + 2 < size && d2 == (nums[i+2] - nums[i+1]) * 2) {
			R = mxStart[i+1];
		}

		ans = max(ans, L + 1 + R);
	}

	return min(size, ans);
}

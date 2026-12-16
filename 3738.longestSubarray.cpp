#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int longestSubarray(vector<int> &nums);
};

int Solution::longestSubarray(vector<int> &nums) {
	size_t size = nums.size();

	int prvLen = 0;
	int curLen = 0;

	int curStart, prvEnd;
	prvEnd = -1;

	int prv, cur = INT32_MIN;
	int ans = 0;
	for (int i = 0; i < size; ++i) {
		prv = cur;
		cur = nums[i];

		if (curLen == 1) {
			curStart = i;
		}

		if (cur >= prv) {
			++curLen;
			ans = max(ans, curLen+1);
			continue;
		}

		if (prvEnd >= 0 && nums[curStart] >= nums[prvEnd]) {
			ans = max(ans, prvLen + curLen);
		}
		if (prvLen > 1 && nums[curStart-1] >= nums[prvEnd-1]) {
			ans = max(ans, prvLen + curLen);
		}

		prvLen = curLen;
		prvEnd = i-1;
		curLen = 1;
	}

	if (prvEnd >= 0 && nums[curStart] >= nums[prvEnd]) {
		ans = max(ans, prvLen + curLen);
	}
	if (prvLen > 1 && nums[curStart-1] >= nums[prvEnd-1]) {
		ans = max(ans, prvLen + curLen);
	}

	return min(ans, (int)size);
}

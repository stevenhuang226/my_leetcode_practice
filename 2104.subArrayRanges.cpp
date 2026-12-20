#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int64_t subArrayRanges(vector<int> &nums);
};

int64_t Solution::subArrayRanges(vector<int> &nums) {
	int size = nums.size();

	int64_t sum = 0;
	for (int i = 0; i < size; ++i) {
		int64_t mn = INT32_MAX;
		int64_t mx = INT32_MIN;
		for (int i2 = i; i2 < size; ++i2) {
			mn = min(mn, (int64_t)nums[i2]);
			mx = max(mx, (int64_t)nums[i2]);

			sum += (mx - mn);
		}
	}

	return sum;
}

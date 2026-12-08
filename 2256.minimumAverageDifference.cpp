#include "shdstd-cpp.h"

using namespace std;

class Solution {
	public:
		int minimumAverageDifference(vector<int> &nums);
};

int Solution::minimumAverageDifference(vector<int> &nums) {
	int size = nums.size();

	int64_t sum = 0;
	for (const int &n : nums) {
		sum += (int64_t)n;
	}

	int64_t prefix = 0;
	int64_t minDif = INT64_MAX;
	int minId = -1;
	for (int i = 0; i < size - 1; ++i) {
		prefix += nums[i];
		int64_t suffix = sum - prefix;

		int64_t absDif = abs(prefix / (i+1) - suffix / (size - i - 1));
		if (absDif < minDif) {
			minId = i;
			minDif = absDif;
		}
	}

	if ((sum / size) < minDif) {
		minId = size-1;
	}

	return minId;
}

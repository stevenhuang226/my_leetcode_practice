#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int64_t minimumCost(vector<int> &nums, vector<int> &cost, int k);
};

int64_t Solution::minimumCost(vector<int> &nums, vector<int> &cost, int k) {
	int size = nums.size();

	int64_t mul = (int64_t)k;

	int numsSum = 0;
	vector<int> costPrefix(size + 1);
	costPrefix[0] = 0;
	for (int i = 0; i < size; ++i) {
		numsSum += nums[i];
		costPrefix[i+1] = costPrefix[i] + cost[i];
	}

	vector<int64_t> minStartCost(size+1, INT64_MAX / 4);
	minStartCost[size] = 0;

	for (int l = size-1; l >= 0; --l) {
		int numsSuffix = 0;
		for (int r = size-1; r >= l; --r) {
			int64_t cost
			= (numsSum - numsSuffix + mul) * (costPrefix[r+1] - costPrefix[l]);

			int64_t rightCost
			= (costPrefix[size] - costPrefix[r+1]) * mul;

			minStartCost[l] = min(
				minStartCost[l],
				minStartCost[r+1] + rightCost + cost
			);

			numsSuffix += nums[r];
		}
	}

	return minStartCost[0];
}

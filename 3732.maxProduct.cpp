#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int64_t maxProduct(vector<int> &nums);
};

int64_t Solution::maxProduct(vector<int> &nums) {
	int mx[2] = {0, 0};

	for (const int &n : nums) {
		int x = abs(n);
		if(x > mx[0]) {
			mx[1] = mx[0];
			mx[0] = x;
		} else if (x > mx[1]) {
			mx[1] = x;
		}
	}

	return (int64_t)mx[0] * (int64_t)mx[1] * (int64_t)(1e5);
}

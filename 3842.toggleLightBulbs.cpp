#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	vector<int> toggleLightBulbs(vector<int> &bulbs);
};

vector<int> Solution::toggleLightBulbs(vector<int> &bulbs) {
	size_t size = bulbs.size();
	size_t expMx = 108;

	vector<bool> state(expMx, false);

	for (const int n : bulbs) {
		state[n] = !state[n];
	}

	vector<int> res;
	for (size_t i = 0; i < expMx; ++i) {
		if (state[i]) {
			res.push_back(i);
		}
	}

	return res;
}

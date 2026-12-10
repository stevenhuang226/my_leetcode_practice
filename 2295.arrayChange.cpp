#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	vector<int> arrayChange(vector<int> &nums, vector<vector<int>> &operations);
};

vector<int> Solution::arrayChange(vector<int> &nums, vector<vector<int>> &operations) {
	unordered_map<int, int> mapping;
	unordered_map<int, int> invMapping;

	for (const vector<int> &v : operations) {
		int f;
		auto it = invMapping.find(v[0]);

		if (it == invMapping.end()) {
			f = v[0];
		} else {
			f = it->second;
		}

		int t = v[1];

		mapping[f] = t;
		invMapping[t] = f;
	}

	vector<int> res(nums.size());
	for (int i = 0; i < nums.size(); ++i) {
		int s = nums[i];

		int t;
		auto it = mapping.find(s);
		if (it == mapping.end()) {
			t = s;
		} else {
			t = it->second;
		}

		res[i] = t;
	}

	return res;
}

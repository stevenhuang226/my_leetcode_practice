#include "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	vector<uint32_t> prv;
	vector<int> memo;
	vector<int> score;

	uint32_t full;
	size_t sz;

	int dfs(uint32_t mask, int cur);
public:
	int maxProfit(int n, vector<vector<int>> &edges, vector<int> &_score);
};

int Solution::dfs(uint32_t mask, int cur) {
	if (mask == full)
		return 0;

	if (memo[mask] != -1)
		return memo[mask];

	int res = 0;
	for (size_t i = 0; i < sz; ++i) {
		if (mask & (1 << i)) continue;
		if ((mask & prv[i] )!= prv[i]) continue;

		int child = dfs(mask | (1 << i), cur + 1) + cur * score[i];
		res = max(res, child);
	}

	return memo[mask] = res;
}

int Solution::maxProfit(int n, vector<vector<int>> &edges, vector<int> &_score) {
	sz = n;
	full = (1 << n) - 1;

	prv = vector<uint32_t>(sz, 0);
	for (vector<int> &e : edges) {
		int f = e[0];
		int t = e[1];

		prv[t] |= (1 << f);
	}

	memo = vector<int>(1 << n, -1);
	score = _score;

	return dfs(0, 1);
}


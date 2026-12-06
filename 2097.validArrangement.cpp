#include "shdstd-cpp.h"

using namespace std;

class ForwardStart {
public:
	vector<int> fhead;
	vector<int> fto;
	vector<int> fnxt;
	size_t edges;

	ForwardStart(size_t n);
	void link(int from, int to);
};

ForwardStart::ForwardStart(size_t n) {
	fhead = vector<int>(n, -1);
	fto = vector<int>(n*2);
	fnxt = vector<int>(n*2);
	edges = 0;
}

void ForwardStart::link(int from, int to)
{
	fto[edges] = to;
	fnxt[edges] = fhead[from];
	fhead[from] = edges;
	++edges;
}

class Solution {
private:
	void dfs(ForwardStart &fs, int cur, int &resId, vector<vector<int>> &cRes);
public:
	vector<vector<int>> validArrangement(vector<vector<int>> &pairs);
};

void Solution::dfs(
	ForwardStart &fs,
	int cur,
	int &resId,
	vector<vector<int>> &cRes) {
	while (fs.fhead[cur] >= 0) {
		int e = fs.fhead[cur];
		int trg = fs.fto[e];
		fs.fhead[cur] = fs.fnxt[e];

		dfs(fs, trg, resId, cRes);
	}

	cRes[--resId][0] = cur;
};

vector<vector<int>> Solution::validArrangement(vector<vector<int>> &pairs) {
	size_t sz = pairs.size();

	unordered_map<int, int> compress;
	vector<int> invCompress(sz+1);
	vector<int> diff(sz+1);

	ForwardStart fs = ForwardStart(sz+1);

	int compressIndex = 0;

	auto getIndex = [&](int x) -> int {
		auto [it, inserted] = compress.try_emplace(x, compressIndex);
		if (inserted) {
			invCompress[compressIndex] = x;
			++compressIndex;
		}
		return it->second;
	};

	for (const vector<int> &v : pairs) {
		int s = v[0];
		int e = v[1];

		int cs = getIndex(s);
		int ce = getIndex(e);

		fs.link(cs, ce);

		++diff[cs]; --diff[ce];
	}

	int dfsStartIndex = 0;
	for (int i = 0; i < sz; ++i) {
		if (diff[i] == 1) {
			dfsStartIndex = i;
			break;
		}
	}

	vector<vector<int>> res(sz+1, vector<int>(2));

	int resId = sz+1;
	dfs(fs, dfsStartIndex, resId, res);

	for (int i = 0; i < sz; ++i) {
		int cs = res[i][0];
		int ce = res[i+1][0];

		int s = invCompress[cs];
		int e = invCompress[ce];

		res[i][0] = s;
		res[i][1] = e;
	}

	res.pop_back();

	return res;
}

#include "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	class ForwardStart;
	struct QueryNode;
	vector<vector<string>> memo;
	vector<string> dfs(int cur, ForwardStart &fs, const int end, vector<string> &WD);
public:
	vector<string> wordBreak(string s, vector<string> wordDict);
};

class Solution::ForwardStart {
public:
	vector<int> head;
	vector<int> to;
	vector<int> nxt;
	vector<int> wordIdx;
	int edges;

	ForwardStart(size_t n);
	void link(int f, int t, int wi);
};

Solution::ForwardStart::ForwardStart(size_t n) {
	head = vector<int>(n, -1);
	to = vector<int>(n * 2);
	nxt = vector<int>(n * 2);
	wordIdx = vector<int>(n * 2);
	edges = 0;
}

void Solution::ForwardStart::link(int f, int t, int wi) {
	to[edges] = t;
	wordIdx[edges] = wi;
	nxt[edges] = head[f];
	head[f] = edges;
	++edges;
}

vector<string> Solution::dfs(int cur, ForwardStart &fs, const int end, vector<string> &WD) {
	if (memo[cur].size() > 0) {
		return memo[cur];
	}

	int nxt = fs.head[cur];
	while (nxt >= 0) {
		int trg = fs.to[nxt];
		int wid = fs.wordIdx[nxt];
		nxt = fs.nxt[nxt];

		if (trg == end) {
			memo[cur].push_back(WD[wid]);
			continue;
		}

		vector<string> child = dfs(trg, fs, end, WD);
		for (const string &s : child) {
			memo[cur].push_back(WD[wid] + " " + s);
		}
	}

	return memo[cur];
}

vector<string> Solution::wordBreak(string s, vector<string> wordDict) {
	int sLen = s.length();
	int wdSz = wordDict.size();
	ForwardStart fs(sLen * wdSz);

	for (int wi = 0; wi < wdSz; ++wi) {
		const string &w = wordDict[wi];
		int wLen = w.length();

		for (int i = 0; i < sLen - wLen + 1; ++i) {
			if (w == s.substr(i, wLen)) {
				fs.link(i, i + wLen, wi);
			}
		}
	}

	memo = vector<vector<string>>(sLen, vector<string>(0));

	return dfs(0, fs, sLen, wordDict);
}

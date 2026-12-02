#include "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	struct UnionFind;
	vector<int> charCount;
	char findMin(array<int, 26> &v);
public:
	string smallestStringWithSwaps(string s, vector<vector<int>>& pairs);
};

struct Solution::UnionFind {
	vector<int> parent;

	UnionFind(size_t n) {
		parent = vector<int>(n);
		for (int i = 0; i < n; ++i) {
			parent[i] = i;
		}
	}

	int find(int trg) {
		if (parent[trg] != trg) {
			parent[trg] = find(parent[trg]);
		}
		return parent[trg];
	}

	void mrg(int a, int b) {
		int ra = find(a);
		int rb = find(b);
		if (ra == rb) return;
		parent[rb] = ra;
	}
};

char Solution::findMin(array<int, 26> &v) {
	for (int i = 0; i < 26; ++i) {
		if (v[i] > 0) {
			--v[i];
			return i + 'a';
		}
	}
	return '0';
}

string Solution::smallestStringWithSwaps(string s, vector<vector<int>> &pairs) {
	size_t sz = s.length();
	UnionFind uf(sz);

	for (const vector<int> &v : pairs) {
		uf.mrg(v[0], v[1]);
	}
	vector<bool> visited(sz, false);
	unordered_map<int, array<int, 26>> um;
	for (int i = 0; i < sz; ++i) {
		int c = s[i] - 'a';

		int root = uf.find(i);
		++um[root][c];
	}

	string res;
	res.resize(sz);
	for (int i = 0; i < sz; ++i) {
		int root = uf.find(i);
		res[i] = findMin(um[root]);
	}

	return res;
}

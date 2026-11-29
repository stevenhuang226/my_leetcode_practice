#include "shdstd-cpp.h"
using namespace std;


#define EXP_MX_SIZE 1008
class Solution {
private:
	struct UnionFind;
public:
	vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests);
};

struct Solution::UnionFind {
	vector<int> parent;
	vector<bitset<EXP_MX_SIZE>> members;
	vector<bitset<EXP_MX_SIZE>> blocked;
	size_t size;

	UnionFind(size_t size);
	int find(int target);
	bool link(int a, int b);
};

Solution::UnionFind::UnionFind(size_t size) {
	size = size;
	parent = vector<int>(size);
	members = vector<bitset<EXP_MX_SIZE>>(size);
	blocked = vector<bitset<EXP_MX_SIZE>>(size);
	for (int i = 0; i < size; ++i) {
		parent[i] = i;
		members[i].set(i);
	}
}

int Solution::UnionFind::find(int target) {
	if (parent[target] != target) {
		parent[target] = find(parent[target]);
	}
	return parent[target];
}

bool Solution::UnionFind::link(int a, int b) {
	int root_a = find(a);
	int root_b = find(b);

	if (root_a == root_b) return true;

	if ((blocked[root_a] & members[root_b]).any()) {
		return false;
	}

	parent[root_b] = root_a;

	members[root_a] |= members[root_b];
	blocked[root_a] |= blocked[root_b];

	return true;
}

vector<bool> Solution::friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
	UnionFind uf(n+1);

	for (const vector<int>& r : restrictions) {
		uf.blocked[r[0]].set(r[1]);
		uf.blocked[r[1]].set(r[0]);
	}

	vector<bool> res(requests.size());

	for (int i = 0; i < requests.size(); ++i) {
		int r0 = requests[i][0];
		int r1 = requests[i][1];
		res[i] = uf.link(r0, r1);
	}

	return res;
}

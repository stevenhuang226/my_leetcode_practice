#include "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	enum VisState {
		UNVISITED,
		VISITING,
		VISITED
	};

	class LinkArr;
	int8_t dfsSort(class LinkArr &arr, vector<int> &res, vector<VisState> &visited, int cur);
public:
	vector<int> sortItems(
		int itemNum,
		int groupNum,
		vector<int> &group,
		vector<vector<int>> &beforeItems
	);
};

class Solution::LinkArr {
private:
	ssize_t edges;
public:
	vector<int> head;
	vector<int> to;
	vector<int> nxt;
	LinkArr(size_t hd, size_t ns);
	void link(int from, int to);
};

Solution::LinkArr::LinkArr(size_t hd, size_t ns) {
	head = vector<int>(hd, -1);
	to = vector<int>(ns * 2);
	nxt = vector<int>(ns * 2);
	edges = 0;
}

void Solution::LinkArr::link(int from, int trg) {
	to[edges] = trg;
	nxt[edges] = head[from];
	head[from] = edges;
	++edges;
}

int8_t Solution::dfsSort(
	class LinkArr &arr,
	vector<int> &res,
	vector<VisState> &visited,
	int cur
) {
	int nxt = arr.head[cur];
	while (nxt >= 0) {
		int trg = arr.to[nxt];
		nxt = arr.nxt[nxt];

		/* target node on dfs path, failed */
		if (visited[trg] == VISITING) return -1;

		/* target node already visited (other dfs path), skip */
		if (visited[trg] == VISITED) continue;

		visited[trg] = VISITING;

		int8_t d = dfsSort(
			arr,
			res,
			visited,
			trg
		);

		if (d) return -1;
	}

	visited[cur] = VISITED;
	res.push_back(cur);
	return 0;
}

vector<int> Solution::sortItems(int itemNum, int groupNum, vector<int> &group, vector<vector<int>> &beforeItems) {
	/* build group graph */
	/* sort group */

	for (int &g : group) {
		if (g < 0) {
			g = groupNum++;
		}
	}

	LinkArr groupGraph(groupNum, itemNum);
	LinkArr itemGraph(itemNum, itemNum);
	LinkArr groupItem(groupNum, itemNum);
	for (int i = 0; i < beforeItems.size(); ++i) {
		int g = group[i];
		groupItem.link(g, i);
		for (const int n : beforeItems[i]) {
			int tg = group[n];
			if (tg != g) {
				groupGraph.link(g, tg);
			} else {
				itemGraph.link(i, n);
			}
		}
	}

	vector<VisState> groupVisited(groupNum);
	vector<int> groupOrder;
	for (int i = 0; i < groupNum; ++i) {
		if (groupVisited[i] == VISITED) continue;
		int d = dfsSort(
			groupGraph,
			groupOrder,
			groupVisited,
			i
		);

		if (d < 0) {
			return vector<int>(0);
		}
	}

	vector<VisState> itemVisited(itemNum);
	vector<int> res;
	for (const int g : groupOrder) {
		int nxt = groupItem.head[g];
		while (nxt >= 0) {
			int trg = groupItem.to[nxt];
			nxt = groupItem.nxt[nxt];

			if (itemVisited[trg] == VISITED) continue;
			int8_t d = dfsSort(
				itemGraph,
				res,
				itemVisited,
				trg
			);

			if (d < 0) {
				return vector<int>(0);
			}
		}
	}

	return res;
}

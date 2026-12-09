#include "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	static inline int charMap(char c) {
		if (c >= '0' && c <= '9') {
			return c - '0';
		} else if (c >= 'a' && c <= 'z') {
			return c - 'a' + 10;
		} else if (c >= 'A' && c <= 'Z') {
			return c - 'A' + 36;
		}
		return -1;
	}

	static constexpr int cSize = 62;
public:
	bool matchReplacement(string s, string sub, vector<vector<char>> &mapping);
};

bool Solution::matchReplacement(string s, string sub, vector<vector<char>> &mapping) {
	int sLen = s.length();
	int subLen = sub.length();

	vector<vector<bool>> change(cSize, vector<bool>(cSize, false));
	for (int i = 0; i < cSize; ++i) {
		change[i][i] = true;
	}
	for (const vector<char> &v : mapping) {
		int v0 = charMap(v[0]);
		int v1 = charMap(v[1]);
		change[v0][v1] = true;
	}

	int nxtStart = 0;
	int subHeadC = charMap(sub[0]);
	for (int i = 0; i < sLen - subLen + 1; ) {
		int o;

		for (o = 0; o < subLen; ++o) {
			int subC = charMap(sub[o]);
			int sC = charMap(s[i + o]);

			if (o && i == nxtStart && change[subHeadC][sC]) {
				nxtStart = i + o;
			}

			if (!change[subC][sC])
				break;
		}

		if (o == subLen)
			return true;
		if (i == nxtStart) {
			nxtStart = i + o + 1;
		}
		i = nxtStart;
	}

	return false;
}

#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	bool canMakeSubsequence(string s, string t);
};

bool Solution::canMakeSubsequence(string s, string t) {
	int sz = s.length();
	int tz = t.length();

	if (sz > tz)
		return false;
	if (sz == 1 && tz == 1)
		return true;

	vector<int> forwardMatchLen(tz+1);
	forwardMatchLen[0] = 0;

	int len = 0;
	for (int i = 0; i < tz; ++i) {
		if (s[len] == t[i]) {
			++len;
		}

		forwardMatchLen[i+1] = len;
	}

	len = 0;
	int prvLen = 0;
	for (int i = tz - 1; i >= 0; --i) {
		if (s[sz - len - 1] == t[i]) {
			++len;
		}

		if (prvLen + forwardMatchLen[i]  + 1 >= s.length()) {
			return true;
		}

		prvLen = len;
	}

	return false;
}

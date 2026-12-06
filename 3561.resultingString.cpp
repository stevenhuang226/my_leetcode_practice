#include "shdstd-cpp.h"

using namespace std;

class Solution {
	public:
		string resultingString(string s);
};
string Solution::resultingString(string s) {
	string st;
	st.reserve(s.length());

	for (const char c : s) {
		if (st.length() == 0) {
			st.push_back(c);
			continue;
		}

		int diff = (c - st.back() + 26) % 26;

		if (diff == 1 || diff == 25) {
			st.pop_back();
		} else {
			st.push_back(c);
		}
	}

	return st;
}

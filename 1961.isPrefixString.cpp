#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	bool isPrefixString(string s, vector<string> &words);
};

bool Solution::isPrefixString(string s, vector<string> &words) {

	string cmp = "";
	for (int i = 0; i < words.size(); ++i) {
		cmp += words[i];

		if (cmp == s) return true;

		if (cmp.length() > s.length()) return false;
	}

	return false;
}

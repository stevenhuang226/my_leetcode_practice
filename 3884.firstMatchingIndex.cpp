#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int firstMatchingIndex(string s);
};

int Solution::firstMatchingIndex(string s) {
	int size = s.length();

	int res = -1;
	for (int i = 0; i * 2 < size; ++i) {
		int l = i;
		int r = size - i - 1;

		if (s[l] == s[r]) {
			res = i;
			break;
		}
	}

	return res;
}

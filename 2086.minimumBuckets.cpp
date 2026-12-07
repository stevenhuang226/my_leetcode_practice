#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int minimumBuckets(string hamsters);
};

int Solution::minimumBuckets(string hamsters) {
	size_t sz = hamsters.length();

	int cnt = 0;
	for (int l = 0; l < sz - 1; ++l) {
		if (hamsters[l] == 'H' && hamsters[l+1] == '.') {
			hamsters[l] = 'h';
			hamsters[l+1] = 'b';
			++cnt;
		} else if (hamsters[l] == 'b' && hamsters[l+1] == 'H') {
			hamsters[l+1] = 'h';
		}
	}

	for (int r = sz-1; r > 0; --r) {
		if (hamsters[r] == 'H' && hamsters[r-1] == '.') {
			hamsters[r] = 'h';
			hamsters[r-1] = 'b';
			++cnt;
		}

		if (hamsters[r] == 'H') {
			return -1;
		}
	}

	if (hamsters[0] == 'H')
		return -1;

	return cnt;
}

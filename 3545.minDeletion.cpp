#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int minDeletion(string s, int k) {
		vector<int> freq(26, 0);
		for (const char c : s) {
			++freq[c-'a'];
		}

		sort(freq.begin(), freq.end());

		int sum = 0;
		for (int i = 0; i < (26 - k); ++i) {
			sum += freq[i];
		}

		return sum;
	}
};

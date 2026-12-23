#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int64_t appealSum(string s);
};

int64_t Solution::appealSum(string s) {
	size_t size = s.length();

	vector<int> freq(26, 0);

	int prv = s[0] - 'a';

	int64_t sum = 0;
	int64_t freqSum = 0;
	for (const char c : s) {
		int cur = c - 'a';

		freqSum -= freq[cur];
		freq[cur] = freq[prv] + 1;
		freqSum += freq[cur];

		sum += freqSum;
		prv = cur;
	}

	return sum;
}

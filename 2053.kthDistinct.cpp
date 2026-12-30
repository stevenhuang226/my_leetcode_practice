#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	string kthDistinct(vector<string> &arr, int k);
};

string Solution::kthDistinct(vector<string> &arr, int k) {
	unordered_map<string, uint32_t> hashMap;

	for (const string &s : arr) {
		++hashMap[s];
	}

	int distinctCnt = 0;
	for (const string &s : arr) {
		if (hashMap[s] == 1)
			++distinctCnt;

		if (distinctCnt == k) {
			return s;
		}
	}

	return "";
}

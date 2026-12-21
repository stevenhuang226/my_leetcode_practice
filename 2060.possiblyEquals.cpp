#include  "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	int8_t memo[41][41][2008];
	string str1, str2;
	int len1, len2;
	int8_t dfs(int p1, int p2, int diff);
public:
	bool possiblyEquals(string s1, string s2);
};

int8_t Solution::dfs(int p1, int p2, int diff) {
	if (p1 == len1 && p2 == len2) {
		return diff == 0;
	}

	int offset = 1000;
	int8_t &res = memo[p1][p2][diff + offset];

	if (res != -1)
		return res;

	res = 0;

	for (int i = p1, num = 0; i < len1 && i < p1 + 3 && isdigit(str1[i]); ++i) {
		num = num * 10 + str1[i] - '0';
		if (dfs(i+1, p2, diff + num)) {
			res = 1; return res;
		}
	}
	for (int i = p2, num = 0; i < len2 && i < p2 + 3 && isdigit(str2[i]); ++i) {
		num = num * 10 + str2[i] - '0';
		if (dfs(p1, i+1, diff - num)) {
			res = 1; return res;
		}
	}

	if (diff < 0 && p1 < len1 && islower(str1[p1])
	&& dfs(p1+1, p2, diff+1)) {
		res = 1; return res;
	}
	if (diff > 0 && p2 < len2 && islower(str2[p2])
	&& dfs(p1, p2+1, diff-1)) {
		res = 1; return res;
	}

	if (diff == 0 && p1 < len1 && p2 < len2
	&& islower(str1[p1]) && islower(str2[p2])
	&& str1[p1] == str2[p2]
	&& dfs(p1+1, p2+1, diff)) {
		res = 1; return res;
	}

	return res;
}

bool Solution::possiblyEquals(string s1, string s2) {

	str1 = s1;
	str2 = s2;

	len1 = s1.length();
	len2 = s2.length();

	memset(memo, 0xff, sizeof(memo));

	return dfs(0, 0, 0);
}

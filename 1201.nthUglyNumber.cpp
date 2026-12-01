#include "shdstd-cpp.h"

using namespace std;

class Solution {
private:
	int64_t a, b, c, ab, bc, ca, abc;
	int countBeforeN(int64_t n);
public:
	int nthUglyNumber(int n, int _a, int _b, int _c);
};

int Solution::countBeforeN(int64_t n) {
	return n / a
	+ n / b
	+ n / c
	- n / ab
	- n / bc
	- n / ca +
	n / abc;
}

int Solution::nthUglyNumber(int n, int _a, int _b, int _c) {
	a = _a;
	b = _b;
	c = _c;

	ab = lcm(a, b);
	bc = lcm(b, c);
	ca = lcm(c, a);

	abc = lcm(ab, c);

	int64_t left = 0;
	int64_t right = 2e9+7;
	while (left < right) {
		int64_t mid = (left + right) / 2;

		if (countBeforeN(mid) < n) {
			left = mid + 1;
		} else {
			right = mid;
		}
	}

	return left;
}

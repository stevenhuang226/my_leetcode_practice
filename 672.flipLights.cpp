#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int flipLights(int _n, int _presses);
};

int Solution::flipLights(int _n, int _presses) {
	/*
	 * bit mask for b0 b1 b2 b3
	 * b0: 111
	 * b1: 010
	 * b2: 101
	 * b3: 100
	 */

	int res[4][3] = {
	/* presses == 0 */
		{1, 1, 1},
	/* presses == 1 */
		{2, 3, 4},
	/* presses == 2 */
		{2, 4, 7},
	/* presses >= 3 */
		{2, 4, 8}
	};

	int n = min(_n, 3);
	int p = min(_presses, 3);

	return res[p][n-1];
}

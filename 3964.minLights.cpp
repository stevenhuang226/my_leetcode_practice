#include "shdstd-cpp.h"

using namespace std;

class Solution {
public:
	int minLights(vector<int> &lights);
};

int Solution::minLights(vector<int> &lights) {
	int size = lights.size();

	vector<bool> illuminated(size);
	int c = 0;
	for (int i = 0; i < size; ++i) {
		c = (lights[i]) ? max(c, lights[i]+1) : c;
		illuminated[i] = (c-- > 0);
	}
	c = 0;
	int res = 0, darkCnt = 0;
	for (int i = size-1; i >= 0; --i) {
		c = (lights[i]) ? max(c, lights[i]+1) : c;
		illuminated[i] = illuminated[i] || (c > 0);
		--c;

		bool cur = illuminated[i];
		if (!cur) {
			++darkCnt;
			continue;
		}
		if (darkCnt > 0 && cur) {
			res += (darkCnt-1)/3+1;
			darkCnt = 0;
		}
	}
	if (darkCnt > 0) {
		res += (darkCnt-1)/3+1;
	}

	return res;
}

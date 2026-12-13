#include "shdstd.h"

typedef struct {
	int ways;
	int ones;
} Count;

Count memo[10];

Count dfs(int *num, int cur, int8_t tight)
{
	if (cur < 0) {
		return (Count){1, 0};
	}

	if (!tight && memo[cur].ways > 0) {
		return memo[cur];
	}

	int lim = tight ? num[cur] : 9;

	Count res = {0, 0};

	for (int i = 0; i <= lim; ++i) {
		Count child = dfs(
			num,
			cur-1,
			tight && (i == lim)
		);

		res.ways += child.ways;
		res.ones += child.ones + (i == 1) * (child.ways);
	}

	if (!tight) {
		memo[cur] = res;
	}

	return res;
}

int countDigitOne(int n)
{
	memset(memo, 0xff, sizeof(memo));

	int num[10];
	int len = 0;
	while (n) {
		num[len++] = n % 10;
		n /= 10;
	}

	Count res = dfs(num, len-1, true);

	return res.ones;
}

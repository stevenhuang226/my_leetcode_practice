#include "shdstd.h"

#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#define MIN(x, y) (((x) < (y)) ? (x) : (y))
int smax(int a, int b)
{
	return MAX(a, b);
}

int maxProfit(int k, int *prices, int pricesSize)
{
	int *bought = malloc((k + 1) * sizeof(int));
	int *selled = malloc((k + 1) * sizeof(int));

	for (int i = 0; i <= k; ++i) {
		bought[i] = INT32_MIN;
		selled[i] = 0;
	}

	for (int i = 0; i < pricesSize; ++i) {
		int p = prices[i];
		for (int t = k; t > 0; --t) {
			selled[t] = smax(selled[t], bought[t] + p);
			bought[t] = smax(bought[t], selled[t-1] - p);
		}
	}

	int res = selled[k];

	free(bought); bought = NULL;
	free(selled); selled = NULL;

	return res;
}

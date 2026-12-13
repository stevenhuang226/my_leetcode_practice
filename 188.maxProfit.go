package main

import "math"

func maxProfit(k int, prices []int) int {
	bought := make([]int, k+1)
	selled := make([]int, k+1)

	for i := range bought {
		bought[i] = math.MinInt
	}

	for _, p := range prices {
		for t := k; t > 0; t-- {
			selled[t] = max(selled[t], bought[t]+p)
			bought[t] = max(bought[t], selled[t-1]-p)
		}
	}

	return selled[k]
}

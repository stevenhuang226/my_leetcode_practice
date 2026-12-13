package main

func countDigitOne(n int) int {
	num := [10]int{}
	size := 0

	for n > 0 {
		num[size] = n % 10
		n /= 10
		size++
	}

	type Count struct {
		ways int
		ones int
	}

	memo := [10]Count{}

	var dfs func(num [10]int, cur int, tight bool) Count

	dfs = func(num [10]int, cur int, tight bool) Count {
		if cur < 0 {
			return Count{1, 0}
		}

		if !tight && memo[cur].ways > 0 {
			return memo[cur]
		}

		lim := 9
		if tight {
			lim = num[cur]
		}

		res := Count{}

		for i := 0; i <= lim; i++ {
			child := dfs(num, cur-1, tight && i == lim)

			res.ways += child.ways
			res.ones += child.ones

			if i == 1 {
				res.ones += child.ways
			}
		}

		if !tight {
			memo[cur] = res
		}

		return res
	}

	return dfs(num, size-1, true).ones
}

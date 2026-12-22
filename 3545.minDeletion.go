package main

import "sort"

func minDeletion(s string, k int) int {
	freq := make([]int, 26)

	for i := 0; i < len(s); i++ {
		freq[s[i]-'a']++
	}

	sort.Ints(freq)

	sum := 0

	for _, f := range freq[0 : 26-k] {
		sum += f
	}

	return sum
}

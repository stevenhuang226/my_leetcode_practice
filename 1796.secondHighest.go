package main

func secondHighest(s string) int {
	mx := -1
	mx2 := -1

	for _, c := range s {
		if c < '0' || c > '9' {
			continue
		}

		d := int(c - '0')

		if d == mx {
			continue
		}

		if d > mx {
			mx2 = mx
			mx = d
		} else if d > mx2 {
			mx2 = d
		}
	}

	return mx2
}

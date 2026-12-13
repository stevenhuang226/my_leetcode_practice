package main

func replaceDigits(s string) string {
	res := []byte(s)

	for i := 1; i < len(s); i += 2 {
		res[i] = s[i-1] + s[i] - '0'
	}

	return string(res)
}

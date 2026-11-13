package main

import (
	"fmt"
	"os"
	"strings"
)

func increasingStraight(str []byte) bool {
	for i := 2; i < len(str); i++ {
		if str[i-1] == str[i-2]+1 && str[i] == str[i-1]+1 {
			return true
		}
	}
	return false
}

func letters(str []byte) bool {
	return !strings.ContainsAny(string(str), "iol")
}

func twoGrams(str []byte) bool {
	found := 0
	i := 1
	for i < len(str) {
		if str[i] == str[i-1] {
			found++
			i += 2 // skip so the pairs can't overlap
		} else {
			i++
		}
	}
	return found >= 2
}

func isValid(str []byte) bool {
	return increasingStraight(str) && twoGrams(str) && letters(str)
}

func increment(str []byte) {
	i := len(str) - 1
	for i >= 0 {
		if str[i] == 'z' {
			str[i] = 'a' // wrap around and carry to the next letter on the left
			i--
		} else {
			str[i]++
			break
		}
	}
}

func nextValid(str []byte) {
	increment(str)
	for !isValid(str) {
		increment(str)
	}
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	password := []byte(strings.TrimSpace(string(data)))

	nextValid(password)
	part1Res := string(password)

	nextValid(password)
	part2Res := string(password)

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}

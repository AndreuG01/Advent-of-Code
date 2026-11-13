package main

import (
	"fmt"
	"os"
	"strings"
)

func snafuToDecimal(snafu string) int {
	number := 0
	for _, char := range snafu {
		digit := int(char - '0')
		if char == '=' {
			digit = -2
		} else if char == '-' {
			digit = -1
		}
		number = number*5 + digit
	}
	return number
}

func decimalToSnafu(number int) string {
	snafu := ""
	for number > 0 {
		// The digits go from -2 to 2, so shift by 2 to use a normal base 5 digit
		digit := (number+2)%5 - 2
		snafu = string("=-012"[digit+2]) + snafu
		number = (number + 2) / 5
	}
	return snafu
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	total := 0
	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		total += snafuToDecimal(line)
	}

	part1Res := decimalToSnafu(total)
	part2Res := 0 // Day 25 has no puzzle for part 2

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

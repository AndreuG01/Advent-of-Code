package main

import (
	"fmt"
	"os"
	"regexp"
	"strconv"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	nums := regexp.MustCompile(`\d+`).FindAllString(string(data), -1)
	row, _ := strconv.Atoi(nums[0])
	col, _ := strconv.Atoi(nums[1])

	// Codes fill the grid by diagonals: (row, col) is on diagonal row + col - 1,
	// and all the diagonals before it hold 1 + 2 + ... + (diagonal - 1) codes
	diagonal := row + col - 1
	position := diagonal*(diagonal-1)/2 + col

	code := 20151125
	for i := 0; i < position-1; i++ {
		code = code * 252533 % 33554393
	}

	fmt.Printf("Part 1 res: %d\n", code)
	fmt.Printf("Part 2 res: %d\n", 0)
}

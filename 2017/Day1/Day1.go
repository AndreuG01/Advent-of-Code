package main

import (
	"fmt"
	"os"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func captcha(digits string, distance int) int {
	total := 0
	for i := 0; i < len(digits); i++ {
		if digits[i] == digits[(i+distance)%len(digits)] { // the list is circular
			total += int(digits[i] - '0')
		}
	}
	return total
}

func main() {
	fileContent := readInput()

	part1Res := captcha(fileContent, 1)
	part2Res := captcha(fileContent, len(fileContent)/2)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

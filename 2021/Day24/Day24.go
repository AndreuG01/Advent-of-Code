package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readLines(path string) []string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.Split(strings.TrimRight(string(data), "\n"), "\n")
}

const blockLength = 18
const numDigits = 14

func lastNumber(line string) int {
	words := strings.Split(line, " ")
	number, _ := strconv.Atoi(words[2])
	return number
}

func findModelNumber(fileContent []string, largest bool) string {
	// The program is 14 almost equal blocks, one per digit, that use z as a stack of base 26 numbers.
	// Blocks with "div z 1" push digit + C. Blocks with "div z 26" pop it, and z only ends at 0 if
	// every one of them finds digit = previous digit + C + B, with B from "add x B" and C from "add y C".
	digits := make([]int, numDigits)
	stack := [][2]int{}
	for i := 0; i < numDigits; i++ {
		divide := lastNumber(fileContent[i*blockLength+4])
		b := lastNumber(fileContent[i*blockLength+5])
		c := lastNumber(fileContent[i*blockLength+15])
		if divide == 1 {
			stack = append(stack, [2]int{i, c})
		} else {
			top := stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			previous, previousC := top[0], top[1]
			difference := previousC + b // digits[i] = digits[previous] + difference
			if largest {
				digits[previous] = min(9, 9-difference)
			} else {
				digits[previous] = max(1, 1-difference)
			}
			digits[i] = digits[previous] + difference
		}
	}
	number := ""
	for _, digit := range digits {
		number += strconv.Itoa(digit)
	}
	return number
}

func main() {
	fileContent := readLines(os.Args[1])

	part1Res := findModelNumber(fileContent, true)
	part2Res := findModelNumber(fileContent, false)

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}

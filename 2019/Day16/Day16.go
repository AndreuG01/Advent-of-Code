package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func abs(value int) int {
	if value < 0 {
		return -value
	}
	return value
}

func phase(signal []int) []int {
	// The pattern of output i is blocks of i + 1 values: 0, 1, 0, -1.
	// With running sums, each block is a single subtraction
	size := len(signal)
	sums := make([]int, size+1)
	for i, value := range signal {
		sums[i+1] = sums[i] + value
	}
	result := make([]int, size)
	for i := 0; i < size; i++ {
		block := i + 1
		total := 0
		sign := 1
		for start := i; start < size; start += 2 * block {
			total += sign * (sums[min(start+block, size)] - sums[start])
			sign = -sign
		}
		result[i] = abs(total) % 10
	}
	return result
}

func digitsToString(digits []int) string {
	text := ""
	for _, digit := range digits {
		text += strconv.Itoa(digit)
	}
	return text
}

func main() {
	fileContent := readInput(os.Args[1])

	part2Res := "0"

	digits := []int{}
	for _, char := range fileContent {
		digits = append(digits, int(char-'0'))
	}

	signal := digits
	for i := 0; i < 100; i++ {
		signal = phase(signal)
	}
	part1Res := digitsToString(signal[:8])

	// The message is in the second half of the signal. There the pattern is only
	// zeros and then ones, so each digit is the sum of itself and all the next ones
	offset, _ := strconv.Atoi(fileContent[:7])
	totalSize := len(digits) * 10000
	if totalSize/2 <= offset && offset < totalSize {
		tail := make([]int, totalSize-offset)
		for i := range tail {
			tail[i] = digits[(offset+i)%len(digits)]
		}
		for i := 0; i < 100; i++ {
			for j := len(tail) - 2; j >= 0; j-- {
				tail[j] = (tail[j] + tail[j+1]) % 10
			}
		}
		part2Res = digitsToString(tail[:min(8, len(tail))])
	}

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}

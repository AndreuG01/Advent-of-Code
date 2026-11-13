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

func countZeroFreq(numbers []string) []int {
	zeros := make([]int, len(numbers[0]))
	for _, number := range numbers {
		for i := range number {
			if number[i] == '0' {
				zeros[i]++
			}
		}
	}
	return zeros
}

func binaryValue(number string) int {
	value, _ := strconv.ParseInt(number, 2, 64)
	return int(value)
}

func findRating(numbers []string, mostCommon bool) int {
	idxToCompare := 0
	for len(numbers) != 1 {
		// Every time that we remove elements, we have to recalculate the frequencies
		zerosWin := countZeroFreq(numbers)[idxToCompare] > len(numbers)/2
		keep := byte('1')
		if zerosWin == mostCommon {
			keep = '0'
		}
		remaining := []string{}
		for _, number := range numbers {
			if number[idxToCompare] == keep {
				remaining = append(remaining, number)
			}
		}
		numbers = remaining
		idxToCompare++
	}
	return binaryValue(numbers[0])
}

func main() {
	fileContent := readLines(os.Args[1])

	gammaRate := ""
	epsilonRate := ""
	for _, zeros := range countZeroFreq(fileContent) {
		if zeros > len(fileContent)/2 {
			gammaRate += "0"
			epsilonRate += "1"
		} else {
			gammaRate += "1"
			epsilonRate += "0"
		}
	}

	part1Res := binaryValue(gammaRate) * binaryValue(epsilonRate)
	part2Res := findRating(fileContent, true) * findRating(fileContent, false)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

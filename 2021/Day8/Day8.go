package main

import (
	"fmt"
	"os"
	"sort"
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

func matches(signal string, other string) int {
	count := 0
	for _, char := range other {
		if strings.ContainsRune(signal, char) {
			count++
		}
	}
	return count
}

func sortedChars(signal string) string {
	chars := strings.Split(signal, "")
	sort.Strings(chars)
	return strings.Join(chars, "")
}

// Takes out of signals the first one with this many matches, and returns it
func takeMatching(signals *[]string, other string, accepts func(int) bool) string {
	for i, signal := range *signals {
		if accepts(matches(signal, other)) {
			*signals = append((*signals)[:i], (*signals)[i+1:]...)
			return signal
		}
	}
	return ""
}

func main() {
	fileContent := readLines(os.Args[1])

	part1Res := 0
	part2Res := 0

	for _, line := range fileContent {
		parts := strings.Split(line, " | ")
		signals := strings.Split(parts[0], " ")
		output := strings.Split(parts[1], " ")

		for _, digit := range output {
			if len(digit) == 2 || len(digit) == 3 || len(digit) == 4 || len(digit) == 7 {
				part1Res++
			}
		}

		numbers := make([]string, 10)
		fiveLengthList := []string{}
		sixLengthList := []string{}
		for _, signal := range signals {
			switch len(signal) {
			case 2:
				numbers[1] = signal
			case 4:
				numbers[4] = signal
			case 3:
				numbers[7] = signal
			case 7:
				numbers[8] = signal
			case 5:
				fiveLengthList = append(fiveLengthList, signal)
			default:
				sixLengthList = append(sixLengthList, signal)
			}
		}

		// Given a 1 and 2, 3, 5, only the 3 has both segments of the 1
		numbers[3] = takeMatching(&fiveLengthList, numbers[1], func(count int) bool { return count == 2 })

		// Given a 4 and 2, 5, the 5 has 3 of its segments
		numbers[5] = takeMatching(&fiveLengthList, numbers[4], func(count int) bool { return count == 3 })

		// The remaining number is the 2
		numbers[2] = fiveLengthList[0]

		// Given a 7 and 0, 6, 9, only the 6 doesn't have its 3 segments
		numbers[6] = takeMatching(&sixLengthList, numbers[7], func(count int) bool { return count != 3 })

		// Given a 4 and 0, 9, the 9 has its 4 segments
		numbers[9] = takeMatching(&sixLengthList, numbers[4], func(count int) bool { return count == 4 })

		// The remaining number is the 0
		numbers[0] = sixLengthList[0]

		sortedNumbers := map[string]int{}
		for number, signal := range numbers {
			sortedNumbers[sortedChars(signal)] = number
		}
		value := 0
		for _, digit := range output {
			value = value*10 + sortedNumbers[sortedChars(digit)]
		}
		part2Res += value
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

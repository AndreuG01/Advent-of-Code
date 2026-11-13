package main

import (
	"fmt"
	"os"
	"slices"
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

func groupSizes(password string) []int {
	// The digits never decrease, so equal digits are always next to each other
	sizes := []int{1}
	for i := 1; i < len(password); i++ {
		if password[i] == password[i-1] {
			sizes[len(sizes)-1]++
		} else {
			sizes = append(sizes, 1)
		}
	}
	return sizes
}

func neverDecreases(password string) bool {
	for i := 1; i < len(password); i++ {
		if password[i] < password[i-1] {
			return false
		}
	}
	return true
}

func main() {
	fileContent := readInput(os.Args[1])

	part1Res := 0
	part2Res := 0

	limits := strings.Split(fileContent, "-")
	low, _ := strconv.Atoi(limits[0])
	high, _ := strconv.Atoi(limits[1])

	for number := low; number <= high; number++ {
		password := strconv.Itoa(number)
		if !neverDecreases(password) {
			continue
		}
		sizes := groupSizes(password)
		if slices.Max(sizes) >= 2 {
			part1Res++
		}
		if slices.Contains(sizes, 2) {
			part2Res++
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

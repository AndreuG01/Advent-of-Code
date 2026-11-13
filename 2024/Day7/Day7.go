package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

func concatenate(a, b int64) int64 {
	shift := int64(1)
	for shift <= b {
		shift *= 10
	}
	return a*shift + b
}

// No operation makes the value smaller, so stop as soon as it passes the target
func betterAlternative(target int64, values []int64, idx int, current int64, extraOp bool) bool {
	if current > target {
		return false
	}
	if idx == len(values) {
		return current == target
	}
	if betterAlternative(target, values, idx+1, current+values[idx], extraOp) {
		return true
	}
	if betterAlternative(target, values, idx+1, current*values[idx], extraOp) {
		return true
	}
	return extraOp && betterAlternative(target, values, idx+1, concatenate(current, values[idx]), extraOp)
}

func main() {
	fileContent := readLines(os.Args[1])

	var part1Res, part2Res int64
	for _, line := range fileContent {
		parts := strings.Split(line, ": ")
		target, _ := strconv.ParseInt(parts[0], 10, 64)
		var vals []int64
		for _, num := range strings.Fields(parts[1]) {
			value, _ := strconv.ParseInt(num, 10, 64)
			vals = append(vals, value)
		}
		if betterAlternative(target, vals, 1, vals[0], false) {
			part1Res += target
		}
		if betterAlternative(target, vals, 1, vals[0], true) {
			part2Res += target
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

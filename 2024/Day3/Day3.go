package main

import (
	"fmt"
	"os"
	"regexp"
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

func main() {
	fileContent := readText(os.Args[1])

	part1Res := 0
	part2Res := 0
	doOperation := true

	pattern := regexp.MustCompile(`mul\((\d{1,3}),(\d{1,3})\)|do\(\)|don't\(\)`)
	for _, match := range pattern.FindAllStringSubmatch(fileContent, -1) {
		switch match[0] {
		case "do()":
			doOperation = true
		case "don't()":
			doOperation = false
		default:
			num1, _ := strconv.Atoi(match[1])
			num2, _ := strconv.Atoi(match[2])
			part1Res += num1 * num2
			if doOperation {
				part2Res += num1 * num2
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

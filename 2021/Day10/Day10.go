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

var closingCharacters = map[rune]rune{'[': ']', '(': ')', '<': '>', '{': '}'}
var corruptedScore = map[rune]int{')': 3, ']': 57, '}': 1197, '>': 25137}
var closingScore = map[rune]int{')': 1, ']': 2, '}': 3, '>': 4}

func main() {
	fileContent := readLines(os.Args[1])

	part1Res := 0
	scoreList := []int{}

	for _, line := range fileContent {
		stack := []rune{}
		corrupted := false
		for _, char := range line {
			if _, opening := closingCharacters[char]; opening {
				// If the character is not a closing character, push it to the stack
				stack = append(stack, char)
				continue
			}
			top := stack[len(stack)-1]
			stack = stack[:len(stack)-1]
			if closingCharacters[top] != char {
				// The top character does not close the chunk
				part1Res += corruptedScore[char]
				corrupted = true
				break
			}
		}

		if !corrupted {
			totalScore := 0
			for i := len(stack) - 1; i >= 0; i-- {
				totalScore = totalScore*5 + closingScore[closingCharacters[stack[i]]]
			}
			scoreList = append(scoreList, totalScore)
		}
	}

	sort.Ints(scoreList)
	part2Res := scoreList[len(scoreList)/2]

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

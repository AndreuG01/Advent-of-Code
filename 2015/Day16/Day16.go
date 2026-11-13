package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	text := strings.TrimSpace(string(data))
	fileContent := []string{}
	if text != "" {
		fileContent = strings.Split(text, "\n")
	}

	part1Res := 0
	part2Res := 0

	target := map[string]int{
		"children": 3, "cats": 7, "samoyeds": 2, "pomeranians": 3, "akitas": 0,
		"vizslas": 0, "goldfish": 5, "trees": 3, "cars": 2, "perfumes": 1,
	}

	for i, line := range fileContent {
		line = strings.ReplaceAll(strings.ReplaceAll(line, ":", ""), ",", "")
		parts := strings.Split(line, " ")[2:]
		matches := true
		matches2 := true
		for idx := 0; idx < len(parts); idx += 2 {
			detect := parts[idx]
			val, _ := strconv.Atoi(parts[idx+1])
			expected := target[detect]
			if expected != val {
				matches = false
			}

			// Part 2: cats and trees are lower bounds, pomeranians and goldfish upper bounds
			if detect == "cats" || detect == "trees" {
				if val <= expected {
					matches2 = false
				}
			} else if detect == "pomeranians" || detect == "goldfish" {
				if val >= expected {
					matches2 = false
				}
			} else if expected != val {
				matches2 = false
			}
		}
		if matches {
			part1Res = i + 1
		}
		if matches2 {
			part2Res = i + 1
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

package main

import (
	"fmt"
	"os"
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
	fileContent := readLines(os.Args[1])

	patterns := strings.Split(fileContent[0], ", ")

	part1Res := 0
	part2Res := 0
	for _, design := range fileContent[2:] {
		// ways[i] counts the arrangements of the design from position i on. Every
		// arrangement starts with some towel that matches the beginning, followed
		// by any arrangement of what is left.
		ways := make([]int, len(design)+1)
		ways[len(design)] = 1
		for i := len(design) - 1; i >= 0; i-- {
			for _, towel := range patterns {
				if strings.HasPrefix(design[i:], towel) {
					ways[i] += ways[i+len(towel)]
				}
			}
		}
		if ways[0] > 0 {
			part1Res++
		}
		part2Res += ways[0]
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

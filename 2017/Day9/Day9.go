package main

import (
	"fmt"
	"os"
	"strings"
)

func readInput() string {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

func main() {
	fileContent := readInput()

	part1Res := 0
	part2Res := 0

	depth := 0
	inGarbage := false
	for i := 0; i < len(fileContent); i++ {
		char := fileContent[i]
		if inGarbage {
			if char == '!' {
				i++ // skip the canceled character
			} else if char == '>' {
				inGarbage = false
			} else {
				part2Res++
			}
		} else if char == '<' {
			inGarbage = true
		} else if char == '{' {
			depth++
			part1Res += depth
		} else if char == '}' {
			depth--
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

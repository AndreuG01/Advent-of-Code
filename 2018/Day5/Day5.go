package main

import (
	"fmt"
	"os"
	"strings"
)

func react(polymer string, removed byte) int {
	// Same letter, opposite case: their codes differ by exactly 32
	stack := []byte{}
	for i := 0; i < len(polymer); i++ {
		unit := polymer[i]
		if unit|32 == removed {
			continue
		}
		top := len(stack) - 1
		if top >= 0 && (stack[top]^unit) == 32 {
			stack = stack[:top]
		} else {
			stack = append(stack, unit)
		}
	}
	return len(stack)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := react(fileContent, 0)
	part2Res := len(fileContent)

	for letter := byte('a'); letter <= 'z'; letter++ {
		if strings.IndexByte(strings.ToLower(fileContent), letter) < 0 {
			continue
		}
		part2Res = min(part2Res, react(fileContent, letter))
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

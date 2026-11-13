package main

import (
	"fmt"
	"os"
	"strings"
)

// Characters the line stands for, once the quotes and escapes are read
func memoryLength(line string) int {
	length := 0
	for i := 1; i < len(line)-1; i++ {
		if line[i] == '\\' {
			if line[i+1] == 'x' {
				i += 3
			} else {
				i++
			}
		}
		length++
	}
	return length
}

// Length of the line encoded again: new quotes, and " and \ get escaped
func encodedLength(line string) int {
	return len(line) + 2 + strings.Count(line, "\"") + strings.Count(line, "\\")
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Fields(string(data))

	part1Res := 0
	part2Res := 0

	for _, line := range fileContent {
		part1Res += len(line) - memoryLength(line)
		part2Res += encodedLength(line) - len(line)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

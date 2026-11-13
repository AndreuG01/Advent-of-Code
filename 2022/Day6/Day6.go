package main

import (
	"fmt"
	"os"
	"strings"
)

func findMarker(s string, size int) int {
	for i := 0; i < len(s)-size; i++ {
		seen := map[byte]bool{}
		for j := i; j < i+size; j++ {
			seen[s[j]] = true
		}
		if len(seen) == size {
			return i + size
		}
	}
	return 0
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimSpace(string(data)), "\n")

	// The example has several signals, one per line
	for _, line := range fileContent {
		fmt.Printf("Part 1 res: %d\n", findMarker(line, 4))
		fmt.Printf("Part 2 res: %d\n", findMarker(line, 14))
	}
}

package main

import (
	"fmt"
	"os"
	"strings"
)

func priority(repeated byte) int {
	if repeated >= 'a' && repeated <= 'z' {
		return int(repeated-'a') + 1
	}
	return int(repeated-'A') + 1 + 26
}

// common returns the first character of s that is in all the others
func common(s string, others ...string) byte {
	for i := 0; i < len(s); i++ {
		found := true
		for _, other := range others {
			if !strings.Contains(other, s[i:i+1]) {
				found = false
			}
		}
		if found {
			return s[i]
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
	fileContent := strings.Fields(string(data))

	part1Res := 0
	part2Res := 0

	for _, s := range fileContent {
		length := len(s)
		part1Res += priority(common(s[:length/2], s[length/2:]))
	}

	for i := 0; i+2 < len(fileContent); i += 3 {
		part2Res += priority(common(fileContent[i], fileContent[i+1], fileContent[i+2]))
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

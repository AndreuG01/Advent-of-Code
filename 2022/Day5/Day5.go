package main

import (
	"fmt"
	"os"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Split(strings.TrimRight(string(data), "\n"), "\n")

	// Not using a stack since the input comes in reverse order: position 0 is the top
	stacksPart1 := make([]string, 10)
	stacksPart2 := make([]string, 10)
	fillDone := false

	for _, line := range fileContent {
		var how, origin, to int
		if n, _ := fmt.Sscanf(line, "move %d from %d to %d", &how, &origin, &to); n == 3 {
			origin--
			to--
			for i := 0; i < how; i++ {
				stacksPart1[to] = stacksPart1[origin][:1] + stacksPart1[to]
				stacksPart1[origin] = stacksPart1[origin][1:]
			}
			stacksPart2[to] = stacksPart2[origin][:how] + stacksPart2[to]
			stacksPart2[origin] = stacksPart2[origin][how:]
		} else {
			for i, char := range line {
				idx := i + 1
				if char == '1' {
					fillDone = true
				}
				if !fillDone && !strings.ContainsRune(" []", char) {
					stacksPart1[idx/4] += string(char)
					stacksPart2[idx/4] += string(char)
				}
			}
		}
	}

	part1Res := ""
	part2Res := ""
	for i := range stacksPart1 {
		if stacksPart1[i] != "" {
			part1Res += stacksPart1[i][:1]
		}
		if stacksPart2[i] != "" {
			part2Res += stacksPart2[i][:1]
		}
	}

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}

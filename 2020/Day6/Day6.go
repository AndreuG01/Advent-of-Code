package main

import (
	"fmt"
	"math/bits"
	"os"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	for _, group := range strings.Split(fileContent, "\n\n") {
		// One bit per question
		anyone := uint32(0)
		everyone := ^uint32(0)
		for _, person := range strings.Split(group, "\n") {
			answers := uint32(0)
			for _, char := range person {
				answers |= 1 << (char - 'a')
			}
			anyone |= answers
			everyone &= answers
		}
		part1Res += bits.OnesCount32(anyone)
		part2Res += bits.OnesCount32(everyone)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

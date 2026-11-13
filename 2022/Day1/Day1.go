package main

import (
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	calories := []int{}
	for _, elf := range strings.Split(fileContent, "\n\n") {
		total := 0
		for _, line := range strings.Split(elf, "\n") {
			num, _ := strconv.Atoi(line)
			total += num
		}
		calories = append(calories, total)
	}
	sort.Sort(sort.Reverse(sort.IntSlice(calories)))

	part1Res := calories[0]
	part2Res := 0
	for i := 0; i < 3 && i < len(calories); i++ {
		part2Res += calories[i]
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

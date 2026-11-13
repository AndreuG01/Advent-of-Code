package main

import (
	"fmt"
	"os"
	"slices"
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

	part2Res := 0

	numRecipes, _ := strconv.Atoi(fileContent)
	target := []byte{}
	for i := 0; i < len(fileContent); i++ {
		target = append(target, fileContent[i]-'0')
	}

	scores := []byte{3, 7}
	elf1 := 0
	elf2 := 1
	matched := 0 // scores checked so far against the target

	for part2Res == 0 || len(scores) < numRecipes+10 {
		total := scores[elf1] + scores[elf2]
		if total >= 10 {
			scores = append(scores, total/10)
		}
		scores = append(scores, total%10)
		elf1 = (elf1 + 1 + int(scores[elf1])) % len(scores)
		elf2 = (elf2 + 1 + int(scores[elf2])) % len(scores)

		// A round can add two scores, so look at every new position
		for part2Res == 0 && matched+len(target) <= len(scores) {
			if slices.Equal(scores[matched:matched+len(target)], target) {
				part2Res = matched
			}
			matched++
		}
	}

	part1Res := ""
	for _, score := range scores[numRecipes : numRecipes+10] {
		part1Res += strconv.Itoa(int(score))
	}

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

package main

import (
	"fmt"
	"os"
	"strings"
)

func readInput(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimSpace(string(data))
}

// parents[x] = the object that x orbits
var parents = map[string]string{}

func pathToCom(name string) []string {
	path := []string{}
	for {
		parent, found := parents[name]
		if !found {
			return path
		}
		name = parent
		path = append(path, name)
	}
}

func main() {
	fileContent := readInput(os.Args[1])

	part1Res := 0
	part2Res := 0

	for _, line := range strings.Split(fileContent, "\n") {
		names := strings.Split(line, ")")
		parents[names[1]] = names[0]
	}

	for name := range parents {
		part1Res += len(pathToCom(name))
	}

	// The transfers go up to the first common object and back down
	_, youFound := parents["YOU"]
	_, santaFound := parents["SAN"]
	if youFound && santaFound {
		you := pathToCom("YOU")
		santa := pathToCom("SAN")
		inYou := map[string]bool{}
		for _, name := range you {
			inYou[name] = true
		}
		common := 0
		for _, name := range santa {
			if inYou[name] {
				common++
			}
		}
		part2Res = len(you) + len(santa) - 2*common
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

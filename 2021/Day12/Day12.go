package main

import (
	"fmt"
	"os"
	"strings"
)

func readLines(path string) []string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.Split(strings.TrimRight(string(data), "\n"), "\n")
}

var graph = map[string][]string{}

func countPaths(node string, visitedSmall map[string]bool, canRepeat bool) int {
	// Depth first search. visitedSmall has the small caves of the current path.
	if node == "end" {
		return 1
	}

	paths := 0
	for _, child := range graph[node] {
		if child == "start" {
			continue
		}
		if child == strings.ToUpper(child) {
			paths += countPaths(child, visitedSmall, canRepeat)
		} else if !visitedSmall[child] {
			visitedSmall[child] = true
			paths += countPaths(child, visitedSmall, canRepeat)
			delete(visitedSmall, child)
		} else if canRepeat {
			// Second visit to this small cave: it stays in visitedSmall and no more repeats are allowed
			paths += countPaths(child, visitedSmall, false)
		}
	}
	return paths
}

func main() {
	fileContent := readLines(os.Args[1])

	for _, line := range fileContent {
		parts := strings.Split(line, "-")
		graph[parts[0]] = append(graph[parts[0]], parts[1])
		graph[parts[1]] = append(graph[parts[1]], parts[0])
	}

	part1Res := countPaths("start", map[string]bool{}, false)
	part2Res := countPaths("start", map[string]bool{}, true)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

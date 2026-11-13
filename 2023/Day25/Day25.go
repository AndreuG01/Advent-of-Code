package main

import (
	"fmt"
	"os"
	"sort"
	"strings"
)

type Wire struct {
	from, to string
}

type Graph map[string]map[string]bool

// Shortest path that respects the wires already used in that direction
func findPath(graph Graph, source, target string, used map[Wire]bool) map[string]string {
	previous := map[string]string{source: ""}
	queue := []string{source}
	for len(queue) > 0 {
		curr := queue[0]
		queue = queue[1:]
		if curr == target {
			break
		}
		for neighbour := range graph[curr] {
			if _, seen := previous[neighbour]; !seen && !used[Wire{curr, neighbour}] {
				previous[neighbour] = curr
				queue = append(queue, neighbour)
			}
		}
	}
	return previous
}

// Maximum flow with wires of capacity 1. If only 3 paths exist, source and target
// are on different sides of the cut, and the last search can only see the group
// of the source. Returns -1 if they are on the same side
func groupSize(graph Graph, source, target string) int {
	used := map[Wire]bool{}
	for i := 0; i < 3; i++ {
		previous := findPath(graph, source, target, used)
		curr := target
		for previous[curr] != "" {
			before := previous[curr]
			// Going back cancels the flow
			if used[Wire{curr, before}] {
				delete(used, Wire{curr, before})
			} else {
				used[Wire{before, curr}] = true
			}
			curr = before
		}
	}

	reached := findPath(graph, source, target, used)
	if _, exists := reached[target]; exists {
		return -1
	}
	return len(reached)
}

func connect(graph Graph, from, to string) {
	if graph[from] == nil {
		graph[from] = map[string]bool{}
	}
	graph[from][to] = true
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")

	graph := Graph{}
	for _, line := range lines {
		name, others, _ := strings.Cut(line, ": ")
		for _, other := range strings.Fields(others) {
			connect(graph, name, other)
			connect(graph, other, name)
		}
	}

	part1Res := 0
	part2Res := 0

	names := []string{}
	for name := range graph {
		names = append(names, name)
	}
	sort.Strings(names)

	for _, target := range names[1:] {
		if size := groupSize(graph, names[0], target); size >= 0 {
			part1Res = size * (len(names) - size)
			break
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

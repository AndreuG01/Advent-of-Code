package main

import (
	"fmt"
	"os"
	"sort"
	"strings"
)

func readText(path string) string {
	data, err := os.ReadFile(path)
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	return strings.TrimRight(string(data), " \t\r\n")
}

func readLines(path string) []string {
	return strings.Split(readText(path), "\n")
}

type Group map[string]bool

var connections = map[string]Group{}
var cliques []Group

func intersection(a, b Group) Group {
	res := Group{}
	for node := range a {
		if b[node] {
			res[node] = true
		}
	}
	return res
}

func sortedNodes(group Group) []string {
	var nodes []string
	for node := range group {
		nodes = append(nodes, node)
	}
	sort.Strings(nodes)
	return nodes
}

// Bron-Kerbosch builds every maximal group by extending the current one with
// candidates connected to all its members. Picking a pivot avoids trying
// candidates that would only lead to groups already found through the pivot.
func bronKerbosch(group, candidates, excluded Group) {
	if len(candidates) == 0 && len(excluded) == 0 {
		cliques = append(cliques, group)
		return
	}
	pivot := ""
	pivotNeighbours := -1
	for _, nodes := range []Group{candidates, excluded} {
		for _, node := range sortedNodes(nodes) {
			neighbours := len(intersection(connections[node], candidates))
			if neighbours > pivotNeighbours {
				pivot = node
				pivotNeighbours = neighbours
			}
		}
	}

	for _, node := range sortedNodes(candidates) {
		if connections[pivot][node] {
			continue
		}
		extended := Group{node: true}
		for member := range group {
			extended[member] = true
		}
		bronKerbosch(extended, intersection(candidates, connections[node]), intersection(excluded, connections[node]))
		delete(candidates, node)
		excluded[node] = true
	}
}

func main() {
	fileContent := readLines(os.Args[1])

	for _, line := range fileContent {
		parts := strings.Split(line, "-")
		for i := 0; i < 2; i++ {
			if connections[parts[i]] == nil {
				connections[parts[i]] = Group{}
			}
			connections[parts[i]][parts[1-i]] = true
		}
	}

	// For every computer, any two of its neighbours that are also connected to
	// each other form a triangle with it. Only looking at triangles in
	// alphabetical order removes the duplicates found from each of the three corners.
	part1Res := 0
	computers := Group{}
	for computer, neighbours := range connections {
		computers[computer] = true
		for a := range neighbours {
			for b := range neighbours {
				if computer < a && a < b && connections[a][b] {
					if computer[0] == 't' || a[0] == 't' || b[0] == 't' {
						part1Res++
					}
				}
			}
		}
	}
	fmt.Printf("Part 1 res: %d\n", part1Res)

	// Part 2: the LAN party is the largest group where everyone is connected to
	// everyone else (the maximum clique)
	bronKerbosch(Group{}, computers, Group{})

	lanParty := Group{}
	for _, clique := range cliques {
		if len(clique) > len(lanParty) {
			lanParty = clique
		}
	}

	fmt.Printf("Part 2 res: %s\n", strings.Join(sortedNodes(lanParty), ","))
}

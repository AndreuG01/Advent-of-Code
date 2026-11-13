package main

import (
	"container/heap"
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

// Places are numbers: 0 to 25 are the keys, 26 onwards the robots
const firstRobot = 26

// A state keeps the keys in the low 26 bits and 5 bits per robot above them
const placeBits = 5

type Edge struct {
	key      int
	distance int
	doors    int
}

type Item struct {
	steps int
	state int
}

type Queue []Item

func (q Queue) Len() int            { return len(q) }
func (q Queue) Less(i, j int) bool  { return q[i].steps < q[j].steps }
func (q Queue) Swap(i, j int)       { q[i], q[j] = q[j], q[i] }
func (q *Queue) Push(item any)      { *q = append(*q, item.(Item)) }
func (q *Queue) Pop() any {
	old := *q
	item := old[len(old)-1]
	*q = old[:len(old)-1]
	return item
}

func isUpper(char byte) bool { return 'A' <= char && char <= 'Z' }
func isLower(char byte) bool { return 'a' <= char && char <= 'z' }

func edgesFrom(grid [][]byte, startX int, startY int) []Edge {
	// One edge per key: steps to the key, and the doors in the way as a bit mask
	type Step struct{ x, y, steps, doors int }
	edges := []Edge{}
	seen := map[[2]int]bool{{startX, startY}: true}
	queue := []Step{{startX, startY, 0, 0}}
	for len(queue) > 0 {
		current := queue[0]
		queue = queue[1:]
		for _, next := range [][2]int{{current.x + 1, current.y}, {current.x - 1, current.y}, {current.x, current.y + 1}, {current.x, current.y - 1}} {
			char := grid[next[1]][next[0]]
			if char == '#' || seen[next] {
				continue
			}
			seen[next] = true
			newDoors := current.doors
			if isUpper(char) {
				newDoors |= 1 << (char - 'A')
			}
			if isLower(char) {
				edges = append(edges, Edge{int(char - 'a'), current.steps + 1, newDoors})
			}
			queue = append(queue, Step{next[0], next[1], current.steps + 1, newDoors})
		}
	}
	return edges
}

func shortestPath(grid [][]byte) int {
	edges := make([][]Edge, firstRobot+4)
	robots := 0
	allKeys := 0
	for y, row := range grid {
		for x, char := range row {
			if char == '@' {
				edges[firstRobot+robots] = edgesFrom(grid, x, y)
				robots++
			} else if isLower(char) {
				allKeys |= 1 << (char - 'a')
				edges[char-'a'] = edgesFrom(grid, x, y)
			}
		}
	}

	// Dijkstra over (where every robot is, which keys we have)
	start := 0
	for i := 0; i < robots; i++ {
		start |= (firstRobot + i) << (26 + placeBits*i)
	}
	queue := &Queue{{0, start}}
	best := map[int]int{start: 0}
	for queue.Len() > 0 {
		current := heap.Pop(queue).(Item)
		keys := current.state & (1<<26 - 1)
		if keys == allKeys {
			return current.steps
		}
		if current.steps > best[current.state] {
			continue
		}
		for i := 0; i < robots; i++ {
			shift := 26 + placeBits*i
			place := current.state >> shift & 31
			for _, edge := range edges[place] {
				bit := 1 << edge.key
				if keys&bit != 0 || edge.doors&^keys != 0 {
					continue
				}
				state := (current.state&^(31<<shift) | edge.key<<shift) | bit
				steps := current.steps + edge.distance
				if known, found := best[state]; !found || steps < known {
					best[state] = steps
					heap.Push(queue, Item{steps, state})
				}
			}
		}
	}
	return 0
}

func main() {
	fileContent := readInput(os.Args[1])

	part2Res := 0

	grid := [][]byte{}
	for _, line := range strings.Split(fileContent, "\n") {
		grid = append(grid, []byte(line))
	}
	part1Res := shortestPath(grid)

	// Part 2 splits the entrance in four, if the 3x3 around it is open
	entrances := [][2]int{}
	for y, row := range grid {
		for x, char := range row {
			if char == '@' {
				entrances = append(entrances, [2]int{x, y})
			}
		}
	}
	x, y := entrances[0][0], entrances[0][1]
	open := 0
	for dy := -1; dy <= 1; dy++ {
		for dx := -1; dx <= 1; dx++ {
			if grid[y+dy][x+dx] == '.' {
				open++
			}
		}
	}
	if len(entrances) == 1 && open == 8 {
		for dy := -1; dy <= 1; dy++ {
			for dx := -1; dx <= 1; dx++ {
				if dx != 0 && dy != 0 {
					grid[y+dy][x+dx] = '@'
				} else {
					grid[y+dy][x+dx] = '#'
				}
			}
		}
		part2Res = shortestPath(grid)
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

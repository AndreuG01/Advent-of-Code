package main

import (
	"container/heap"
	"fmt"
	"os"
	"regexp"
	"strconv"
	"strings"
)

// Each region type forbids the tool with its same number
const torch = 1

var depth, targetX, targetY int
var erosionLevels = map[[2]int]int{}

func erosion(x int, y int) int {
	key := [2]int{x, y}
	if level, known := erosionLevels[key]; known {
		return level
	}
	geologic := 0
	if (x == 0 && y == 0) || (x == targetX && y == targetY) {
		geologic = 0
	} else if y == 0 {
		geologic = x * 16807
	} else if x == 0 {
		geologic = y * 48271
	} else {
		geologic = erosion(x-1, y) * erosion(x, y-1)
	}
	erosionLevels[key] = (geologic + depth) % 20183
	return erosionLevels[key]
}

func region(x int, y int) int {
	return erosion(x, y) % 3
}

type State struct {
	x, y, tool int
}

type Item struct {
	time  int
	state State
}

type Queue []Item

func (q Queue) Len() int           { return len(q) }
func (q Queue) Less(i, j int) bool { return q[i].time < q[j].time }
func (q Queue) Swap(i, j int)      { q[i], q[j] = q[j], q[i] }
func (q *Queue) Push(item any)     { *q = append(*q, item.(Item)) }
func (q *Queue) Pop() any {
	old := *q
	item := old[len(old)-1]
	*q = old[:len(old)-1]
	return item
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0

	numbers := regexp.MustCompile(`\d+`).FindAllString(fileContent, -1)
	depth, _ = strconv.Atoi(numbers[0])
	targetX, _ = strconv.Atoi(numbers[1])
	targetY, _ = strconv.Atoi(numbers[2])

	// Build the map row by row, so the recursion above stays shallow
	for y := 0; y <= targetY; y++ {
		for x := 0; x <= targetX; x++ {
			part1Res += region(x, y)
		}
	}

	// Dijkstra over (x, y, tool)
	start := State{0, 0, torch}
	times := map[State]int{start: 0}
	queue := &Queue{Item{0, start}}
	for queue.Len() > 0 {
		item := heap.Pop(queue).(Item)
		time, state := item.time, item.state
		if state == (State{targetX, targetY, torch}) {
			part2Res = time
			break
		}
		if time > times[state] {
			continue
		}

		x, y, tool := state.x, state.y, state.tool
		// Change to the other tool allowed here
		moves := []Item{{time + 7, State{x, y, 3 - region(x, y) - tool}}}

		for _, next := range [][2]int{{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}} {
			if next[0] >= 0 && next[1] >= 0 && region(next[0], next[1]) != tool {
				moves = append(moves, Item{time + 1, State{next[0], next[1], tool}})
			}
		}

		for _, move := range moves {
			if known, seen := times[move.state]; !seen || move.time < known {
				times[move.state] = move.time
				heap.Push(queue, move)
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

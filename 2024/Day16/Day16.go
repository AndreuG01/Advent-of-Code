package main

import (
	"container/heap"
	"fmt"
	"math"
	"os"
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

type State struct{ score, x, y, direction int }

type StateHeap []State

func (h StateHeap) Len() int           { return len(h) }
func (h StateHeap) Less(i, j int) bool { return h[i].score < h[j].score }
func (h StateHeap) Swap(i, j int)      { h[i], h[j] = h[j], h[i] }
func (h *StateHeap) Push(v any)        { *h = append(*h, v.(State)) }
func (h *StateHeap) Pop() any {
	old := *h
	last := old[len(old)-1]
	*h = old[:len(old)-1]
	return last
}

const inf = math.MaxInt32

var directions = [4][2]int{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}
var fileContent []string
var numRows, numCols int

func stateId(x, y, direction int) int {
	return (x*numCols+y)*4 + direction
}

// Cheapest cost of every (tile, facing) state from the sources. When searching
// backwards from E, moves go against the facing direction.
func stateCosts(sources []State, backwards bool) []int {
	costs := make([]int, numRows*numCols*4)
	for i := range costs {
		costs[i] = inf
	}
	queue := &StateHeap{}
	for _, source := range sources {
		heap.Push(queue, source)
	}
	for queue.Len() > 0 {
		curr := heap.Pop(queue).(State)
		id := stateId(curr.x, curr.y, curr.direction)
		if costs[id] != inf {
			continue
		}
		costs[id] = curr.score

		// Moving one step, or turning 90 degrees on the spot
		step := 1
		if backwards {
			step = -1
		}
		nx := curr.x + step*directions[curr.direction][0]
		ny := curr.y + step*directions[curr.direction][1]
		if fileContent[nx][ny] != '#' {
			heap.Push(queue, State{curr.score + 1, nx, ny, curr.direction})
		}
		heap.Push(queue, State{curr.score + 1000, curr.x, curr.y, (curr.direction + 1) % 4})
		heap.Push(queue, State{curr.score + 1000, curr.x, curr.y, (curr.direction + 3) % 4})
	}
	return costs
}

func main() {
	fileContent = readLines(os.Args[1])
	numRows = len(fileContent)
	numCols = len(fileContent[0])

	startX, startY, endX, endY := 0, 0, 0, 0
	for x := 0; x < numRows; x++ {
		for y := 0; y < numCols; y++ {
			if fileContent[x][y] == 'E' {
				endX, endY = x, y
			} else if fileContent[x][y] == 'S' {
				startX, startY = x, y
			}
		}
	}

	fromStart := stateCosts([]State{{0, startX, startY, 0}}, false)
	var ends []State
	for direction := 0; direction < 4; direction++ {
		ends = append(ends, State{0, endX, endY, direction})
	}
	fromEnd := stateCosts(ends, true)

	bestScore := inf
	for direction := 0; direction < 4; direction++ {
		bestScore = min(bestScore, fromStart[stateId(endX, endY, direction)])
	}
	fmt.Printf("Part 1 res: %d\n", bestScore)

	// A state is on a best path when the cheapest way from S to it plus the
	// cheapest way from it to E adds up to the best score
	part2Res := 0
	for x := 0; x < numRows; x++ {
		for y := 0; y < numCols; y++ {
			onBestPath := false
			for direction := 0; direction < 4; direction++ {
				id := stateId(x, y, direction)
				if fromStart[id] != inf && fromEnd[id] != inf && fromStart[id]+fromEnd[id] == bestScore {
					onBestPath = true
				}
			}
			if onBestPath {
				part2Res++
			}
		}
	}
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

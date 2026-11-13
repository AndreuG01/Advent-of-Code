package main

import (
	"container/heap"
	"fmt"
	"math"
	"os"
	"strings"
)

type State struct {
	heat, row, col, vertical int
}

type Queue []State

func (queue Queue) Len() int           { return len(queue) }
func (queue Queue) Less(a, b int) bool { return queue[a].heat < queue[b].heat }
func (queue Queue) Swap(a, b int)      { queue[a], queue[b] = queue[b], queue[a] }
func (queue *Queue) Push(elem any)     { *queue = append(*queue, elem.(State)) }
func (queue *Queue) Pop() any {
	old := *queue
	elem := old[len(old)-1]
	*queue = old[:len(old)-1]
	return elem
}

// Dijkstra. After each move the crucible must turn, so the state only needs
// the position and whether the last move was horizontal or vertical
func leastHeatLoss(grid []string, minStraight, maxStraight int) int {
	numRows := len(grid)
	numCols := len(grid[0])

	queue := &Queue{{0, 0, 0, 0}, {0, 0, 0, 1}}
	best := make([]int, numRows*numCols*2)
	for i := range best {
		best[i] = math.MaxInt
	}

	for queue.Len() > 0 {
		curr := heap.Pop(queue).(State)
		if curr.row == numRows-1 && curr.col == numCols-1 {
			return curr.heat
		}
		key := (curr.row*numCols+curr.col)*2 + curr.vertical
		if best[key] <= curr.heat {
			continue
		}
		best[key] = curr.heat

		// Turn and go straight for every allowed distance, on both sides
		for _, sign := range []int{-1, 1} {
			newHeat := curr.heat
			for steps := 1; steps <= maxStraight; steps++ {
				newRow, newCol := curr.row+sign*steps, curr.col
				if curr.vertical == 1 {
					newRow, newCol = curr.row, curr.col+sign*steps
				}
				if newRow < 0 || newRow >= numRows || newCol < 0 || newCol >= numCols {
					break
				}
				newHeat += int(grid[newRow][newCol] - '0')
				if steps >= minStraight {
					heap.Push(queue, State{newHeat, newRow, newCol, 1 - curr.vertical})
				}
			}
		}
	}
	return -1
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	grid := strings.Split(strings.TrimSpace(string(data)), "\n")

	fmt.Printf("Part 1 res: %d\n", leastHeatLoss(grid, 1, 3))
	fmt.Printf("Part 2 res: %d\n", leastHeatLoss(grid, 4, 10))
}

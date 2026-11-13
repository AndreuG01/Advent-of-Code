package main

import (
	"container/heap"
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

type state struct {
	risk, row, column int
}

type riskQueue []state

func (queue riskQueue) Len() int           { return len(queue) }
func (queue riskQueue) Less(i, j int) bool { return queue[i].risk < queue[j].risk }
func (queue riskQueue) Swap(i, j int)      { queue[i], queue[j] = queue[j], queue[i] }
func (queue *riskQueue) Push(value any)    { *queue = append(*queue, value.(state)) }
func (queue *riskQueue) Pop() any {
	old := *queue
	last := old[len(old)-1]
	*queue = old[:len(old)-1]
	return last
}

func lowestRisk(riskMatrix [][]int) int {
	// Dijkstra: always continue from the cheapest point reached so far
	numRows := len(riskMatrix)
	numColumns := len(riskMatrix[0])
	bestRisk := make([][]int, numRows)
	for i := range bestRisk {
		bestRisk[i] = make([]int, numColumns)
		for j := range bestRisk[i] {
			bestRisk[i][j] = -1
		}
	}
	bestRisk[0][0] = 0
	queue := &riskQueue{{0, 0, 0}}
	for queue.Len() > 0 {
		current := heap.Pop(queue).(state)
		if current.row == numRows-1 && current.column == numColumns-1 {
			return current.risk
		}
		if current.risk > bestRisk[current.row][current.column] {
			continue
		}
		for _, step := range [][2]int{{1, 0}, {-1, 0}, {0, 1}, {0, -1}} {
			i := current.row + step[0]
			j := current.column + step[1]
			if i >= 0 && i < numRows && j >= 0 && j < numColumns {
				newRisk := current.risk + riskMatrix[i][j]
				if bestRisk[i][j] == -1 || newRisk < bestRisk[i][j] {
					bestRisk[i][j] = newRisk
					heap.Push(queue, state{newRisk, i, j})
				}
			}
		}
	}
	return -1
}

func main() {
	fileContent := readLines(os.Args[1])

	riskMatrix := [][]int{}
	for _, line := range fileContent {
		row := []int{}
		for _, char := range line {
			row = append(row, int(char-'0'))
		}
		riskMatrix = append(riskMatrix, row)
	}

	numRows := len(riskMatrix)
	numColumns := len(riskMatrix[0])

	// The real cave is the map repeated 5 times in each direction, with risks going up by one each time
	fullMatrix := make([][]int, numRows*5)
	for i := range fullMatrix {
		fullMatrix[i] = make([]int, numColumns*5)
		for j := range fullMatrix[i] {
			fullMatrix[i][j] = (riskMatrix[i%numRows][j%numColumns]+i/numRows+j/numColumns-1)%9 + 1
		}
	}

	part1Res := lowestRisk(riskMatrix)
	part2Res := lowestRisk(fullMatrix)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

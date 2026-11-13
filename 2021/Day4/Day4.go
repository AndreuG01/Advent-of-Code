package main

import (
	"fmt"
	"os"
	"strconv"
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

type element struct {
	number  int
	visited bool
}

type bingo [5][5]element

func readBingos(fileContent []string) []*bingo {
	fields := strings.Fields(strings.Join(fileContent[1:], " "))
	bingos := []*bingo{}
	for i := 0; i < len(fields); i += 25 {
		board := &bingo{}
		for j := 0; j < 25; j++ {
			board[j/5][j%5].number, _ = strconv.Atoi(fields[i+j])
		}
		bingos = append(bingos, board)
	}
	return bingos
}

func bingoWins(board *bingo) bool {
	for i := 0; i < 5; i++ {
		rowDone := true
		columnDone := true
		for j := 0; j < 5; j++ {
			rowDone = rowDone && board[i][j].visited
			columnDone = columnDone && board[j][i].visited
		}
		if rowDone || columnDone {
			return true
		}
	}
	return false
}

// Returns the position of the first bingo that wins, or -1
func getWinningBingo(bingos []*bingo) int {
	for i, board := range bingos {
		if bingoWins(board) {
			return i
		}
	}
	return -1
}

func markNumberVisited(bingos []*bingo, number int) {
	for _, board := range bingos {
		for i := range board {
			for j := range board[i] {
				if board[i][j].number == number {
					board[i][j].visited = true
				}
			}
		}
	}
}

func getScoreBingo(board *bingo, lastNumCalled int) int {
	total := 0
	for _, row := range board {
		for _, cell := range row {
			if !cell.visited {
				total += cell.number
			}
		}
	}
	return total * lastNumCalled
}

func main() {
	fileContent := readLines(os.Args[1])

	intNumbers := []int{}
	for _, field := range strings.Split(fileContent[0], ",") {
		number, _ := strconv.Atoi(field)
		intNumbers = append(intNumbers, number)
	}

	part1Res := 0
	part2Res := 0

	// Part 1: the first bingo to win
	allBingos := readBingos(fileContent)
	for _, number := range intNumbers {
		markNumberVisited(allBingos, number)
		winningBingo := getWinningBingo(allBingos)
		if winningBingo != -1 {
			part1Res = getScoreBingo(allBingos[winningBingo], number)
			break
		}
	}

	// Part 2: the last bingo to win
	allBingos = readBingos(fileContent)
	for _, number := range intNumbers {
		markNumberVisited(allBingos, number)
		winningBingo := getWinningBingo(allBingos)
		// More than one bingo can win at the same time, so all the winning ones have to go
		for winningBingo != -1 && len(allBingos) != 1 {
			allBingos = append(allBingos[:winningBingo], allBingos[winningBingo+1:]...)
			winningBingo = getWinningBingo(allBingos)
		}
		if winningBingo != -1 && len(allBingos) == 1 {
			part2Res = getScoreBingo(allBingos[winningBingo], number)
			break
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

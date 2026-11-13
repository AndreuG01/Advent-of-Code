package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	fileContent := strings.Fields(string(data))

	part1Res := 0
	part2Res := 0

	for _, elem := range fileContent {
		sides := strings.Split(elem, "x")
		l, errL := strconv.Atoi(sides[0])
		if errL != nil {
			panic(errL)
		}
		w, _ := strconv.Atoi(sides[1])
		h, _ := strconv.Atoi(sides[2])

		aSide1 := l * w
		aSide2 := w * h
		aSide3 := h * l

		pSide1 := 2*l + 2*w
		pSide2 := 2*w + 2*h
		pSide3 := 2*h + 2*l

		part1Res += 2*aSide1 + 2*aSide2 + 2*aSide3 + min(aSide2, aSide1, aSide3)
		part2Res += min(pSide1, pSide2, pSide3) + l*w*h
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

var monkeys = map[string][]string{}

func evaluate(name string) int {
	job := monkeys[name]
	if len(job) == 1 {
		num, _ := strconv.Atoi(job[0])
		return num
	}
	left := evaluate(job[0])
	right := evaluate(job[2])
	switch job[1] {
	case "+":
		return left + right
	case "-":
		return left - right
	case "*":
		return left * right
	}
	return left / right
}

func dependsOnHuman(name string) bool {
	if name == "humn" {
		return true
	}
	job := monkeys[name]
	if len(job) == 1 {
		return false
	}
	return dependsOnHuman(job[0]) || dependsOnHuman(job[2])
}

// solveHuman goes down the side with humn, undoing each operation so that name gives target
func solveHuman(name string, target int) int {
	if name == "humn" {
		return target
	}
	job := monkeys[name]
	leftName, op, rightName := job[0], job[1], job[2]
	if dependsOnHuman(leftName) {
		right := evaluate(rightName)
		switch op {
		case "+":
			return solveHuman(leftName, target-right)
		case "-":
			return solveHuman(leftName, target+right)
		case "*":
			return solveHuman(leftName, target/right)
		}
		return solveHuman(leftName, target*right)
	}
	left := evaluate(leftName)
	switch op {
	case "+":
		return solveHuman(rightName, target-left)
	case "-":
		return solveHuman(rightName, left-target)
	case "*":
		return solveHuman(rightName, target/left)
	}
	return solveHuman(rightName, left/target)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	for _, line := range strings.Split(strings.TrimSpace(string(data)), "\n") {
		parts := strings.Split(line, ": ")
		monkeys[parts[0]] = strings.Split(parts[1], " ")
	}

	part1Res := evaluate("root")

	rootLeft, rootRight := monkeys["root"][0], monkeys["root"][2]
	var part2Res int
	if dependsOnHuman(rootLeft) {
		part2Res = solveHuman(rootLeft, evaluate(rootRight))
	} else {
		part2Res = solveHuman(rootRight, evaluate(rootLeft))
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

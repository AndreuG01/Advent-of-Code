package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
)

func lookAndSay(s []byte) []byte {
	newStr := make([]byte, 0, len(s)*2)
	count := 1
	val := s[0]
	for i := 1; i < len(s); i++ {
		if s[i] == val {
			count++
		} else {
			newStr = append(strconv.AppendInt(newStr, int64(count), 10), val)
			count = 1
		}
		val = s[i]
	}
	return append(strconv.AppendInt(newStr, int64(count), 10), val)
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}
	seq := []byte(strings.TrimSpace(string(data)))

	part1Res := 0
	for i := 0; i < 50; i++ {
		seq = lookAndSay(seq)
		if i == 39 {
			part1Res = len(seq)
		}
	}
	part2Res := len(seq)

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

package main

import (
	"crypto/md5"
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
	fileContent := strings.TrimSpace(string(data))

	part1Res := 0
	part2Res := 0
	part1Done := false
	for count := 1; ; count++ {
		res := md5.Sum([]byte(fileContent + strconv.Itoa(count)))
		// Five hex zeros are two zero bytes and a third byte below 16
		if res[0] == 0 && res[1] == 0 && res[2] < 16 {
			if !part1Done {
				part1Res = count
				part1Done = true
			}
			if res[2] == 0 {
				part2Res = count
				break
			}
		}
	}

	fmt.Printf("Part 1 res: %d\n", part1Res)
	fmt.Printf("Part 2 res: %d\n", part2Res)
}

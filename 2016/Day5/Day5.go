package main

import (
	"crypto/md5"
	"encoding/hex"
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

	part1Res := ""
	positions := [8]byte{} // the password of part 2 is filled in any order
	missing := 8

	buffer := []byte(fileContent)
	for index := 0; missing > 0; index++ {
		hash := md5.Sum(strconv.AppendInt(buffer, int64(index), 10))

		// Five zeros are the first two bytes and half of the third
		if hash[0] == 0 && hash[1] == 0 && hash[2] < 16 {
			digest := hex.EncodeToString(hash[:])
			if len(part1Res) < 8 {
				part1Res += string(digest[5])
			}
			position, _ := strconv.ParseInt(digest[5:6], 16, 32)
			if position < 8 && positions[position] == 0 { // only the first one counts
				positions[position] = digest[6]
				missing--
			}
		}
	}

	part2Res := string(positions[:])

	fmt.Printf("Part 1 res: %s\n", part1Res)
	fmt.Printf("Part 2 res: %s\n", part2Res)
}

package main

import (
	"encoding/json"
	"fmt"
	"os"
)

func sumNumbers(obj any, ignoreRed bool) int {
	// Walk the JSON recursively and add up every number found
	total := 0
	switch value := obj.(type) {
	case float64:
		return int(value)
	case []any:
		for _, elem := range value {
			total += sumNumbers(elem, ignoreRed)
		}
	case map[string]any:
		// Part 2: skip any object (not array) that has "red" as a value
		if ignoreRed {
			for _, elem := range value {
				if elem == "red" {
					return 0
				}
			}
		}
		for _, elem := range value {
			total += sumNumbers(elem, ignoreRed)
		}
	}
	return total // strings add nothing
}

func main() {
	data, err := os.ReadFile(os.Args[1])
	if err != nil {
		fmt.Println("The file could not be found")
		os.Exit(1)
	}

	var jsonObj any
	if err := json.Unmarshal(data, &jsonObj); err != nil {
		panic(err)
	}

	fmt.Printf("Part 1 res: %d\n", sumNumbers(jsonObj, false))
	fmt.Printf("Part 2 res: %d\n", sumNumbers(jsonObj, true))
}

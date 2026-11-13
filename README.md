# Advent of Code

This repository contains my solutions to the [Advent of Code](https://adventofcode.com) problems, from 2015 to 2025.

2021 was the first year I attempted. I had recently learned Java, so I used it to solve the problems. In 2022 I used C++, and Python for the other years.

## Years

| Year | Days | Solved first in | Also available in |
|------|------|-----------------|-------------------|
| 2015–2020 | 25 each | Python | C++, Rust, Swift, Java, Go, C, Haskell |
| 2021 | 25 | Java | Python, C++, Rust, Swift, Go, C, Haskell |
| 2022 | 25 | C++ | Python, Rust, Swift, Java, Go, C, Haskell |
| 2023 | 25 | Python | C++, Rust, Swift, Java, Go, C, Haskell |
| 2024 | 25 | Python | C++, Rust, Swift, Java, Go, C, Haskell |
| 2025 | 12 | Python | — |

The language a year was solved in first is its reference: the other languages are ports of it and must give the same answers.

## Layout

Each day lives in `<year>/Dayx`, with one file per language (`Dayx.py`, `Dayx.cpp`, `Dayx.rs`, `Dayx.swift`, `Dayx.java`, `Dayx.go`, `Dayx.c`, `Dayx.hs`) sharing two inputs:

- `data.txt`: the puzzle input. Replace it with yours.
- `example.txt`: the example from the puzzle description.

Every solution takes the input path as its first argument and prints `Part 1 res: ...` and `Part 2 res: ...`.

## Running

Nothing is installed globally. C, C++ and Swift use the compilers from the Apple Command Line Tools. Rust, Java, Go and Haskell (GHC) are installed inside the repository, in the git-ignored `.tools/` folder (about 3 GB, most of it GHC):

```bash
./setup_tools.sh                     # install the local Rust, JDK, Go and GHC (Apple Silicon Macs)
./run.sh 2015 3 rust                 # compile if needed and run on data.txt
./run.sh 2015 3 cpp example.txt      # run on another input (py, cpp, rust, swift, java, go, c, haskell)
./verify.sh 2015                     # compare every language against the year's reference
./new_day.sh 2025 5                  # create a day folder with a Python (or Java) template
```

Compiled files go to the git-ignored `.build/`. To remove the toolchains and compiled files: `rm -rf .tools .build`.


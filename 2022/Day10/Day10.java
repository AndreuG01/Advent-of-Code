import java.nio.file.*;
import java.util.*;

public class Day10 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static char[][] screen = new char[6][40];
    static int cycles = 0;
    static int targetCycles = 20;
    static int numRegister = 1;
    static int part1Res = 0;

    static void tick() {
        cycles += 1;
        int row = (cycles - 1) / 40 % 6;
        int column = (cycles - 1) % 40;
        if (Math.abs(column - numRegister) <= 1) screen[row][column] = '#';
        if (cycles == targetCycles) {
            part1Res += cycles * numRegister;
            targetCycles += 40;
        }
    }

    // The screen shows letters 4 wide and 6 tall, with 1 empty column between them
    static String readLetters() {
        Map<String, String> font = new HashMap<>();
        font.put(".##.#..##..######..##..#", "A");
        font.put("###.#..####.#..##..####.", "B");
        font.put(".##.#..##...#...#..#.##.", "C");
        font.put("#####...###.#...#...####", "E");
        font.put("#####...###.#...#...#...", "F");
        font.put(".##.#..##...#.###..#.###", "G");
        font.put("#..##..######..##..##..#", "H");
        font.put("..##...#...#...##..#.##.", "J");
        font.put("#..##.#.##..#.#.#.#.#..#", "K");
        font.put("#...#...#...#...#...####", "L");
        font.put(".##.#..##..##..##..#.##.", "O");
        font.put("###.#..##..####.#...#...", "P");
        font.put("###.#..##..####.#.#.#..#", "R");
        font.put(".####...#....##....####.", "S");
        font.put("#..##..##..##..##..#.##.", "U");
        font.put("####...#..#..#..#...####", "Z");

        String letters = "";
        for (int start = 0; start < 40; start += 5) {
            String shape = "";
            for (char[] row : screen) shape += new String(row, start, 4);
            letters += font.getOrDefault(shape, "?");
        }
        return letters;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        for (char[] row : screen) Arrays.fill(row, '.');

        for (String line : fileContent) {
            if (line.startsWith("addx")) {
                tick();
                tick();
                numRegister += Integer.parseInt(line.split(" ")[1]);
            } else {
                tick();
            }
        }

        String part2Res = readLetters();

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

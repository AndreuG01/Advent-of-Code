import java.nio.file.*;
import java.util.*;

public class Day8 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int width, height;
    static boolean[][] screen;

    static void rect(int wide, int tall) {
        for (int row = 0; row < tall; row++) {
            for (int col = 0; col < wide; col++) screen[row][col] = true;
        }
    }

    static void rotateRow(int row, int by) {
        boolean[] old = screen[row].clone();
        for (int col = 0; col < width; col++) screen[row][col] = old[Math.floorMod(col - by, width)];
    }

    static void rotateColumn(int col, int by) {
        boolean[] column = new boolean[height];
        for (int row = 0; row < height; row++) column[row] = screen[row][col];
        for (int row = 0; row < height; row++) screen[row][col] = column[Math.floorMod(row - by, height)];
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        // The example uses a smaller screen
        boolean isExample = args[0].contains("example");
        width = isExample ? 7 : 50;
        height = isExample ? 3 : 6;
        screen = new boolean[height][width];

        for (String line : fileContent) {
            String[] words = line.split(" ");
            if (words[0].equals("rect")) {
                // e.g. "rect 3x2"
                String[] size = words[1].split("x");
                rect(Integer.parseInt(size[0]), Integer.parseInt(size[1]));
            } else if (words[1].equals("row")) {
                // e.g. "rotate row y=0 by 4"
                rotateRow(Integer.parseInt(words[2].substring(2)), Integer.parseInt(words[4]));
            } else {
                // e.g. "rotate column x=1 by 1"
                rotateColumn(Integer.parseInt(words[2].substring(2)), Integer.parseInt(words[4]));
            }
        }

        int part1Res = 0;
        for (boolean[] row : screen) {
            for (boolean pixel : row) {
                if (pixel) part1Res += 1;
            }
        }

        // Part 2: the screen shows letters 5 columns wide, the last one usually empty
        Map<String, String> font = new HashMap<>();
        font.put(".##..#..#.#..#.####.#..#.#..#.", "A");
        font.put("###..#..#.###..#..#.#..#.###..", "B");
        font.put(".##..#..#.#....#....#..#..##..", "C");
        font.put("####.#....###..#....#....####.", "E");
        font.put("####.#....###..#....#....#....", "F");
        font.put(".##..#..#.#....#.##.#..#..###.", "G");
        font.put("#..#.#..#.####.#..#.#..#.#..#.", "H");
        font.put(".###...#....#....#....#...###.", "I");
        font.put("..##....#....#....#.#..#..##..", "J");
        font.put("#..#.#.#..##...#.#..#.#..#..#.", "K");
        font.put("#....#....#....#....#....####.", "L");
        font.put(".##..#..#.#..#.#..#.#..#..##..", "O");
        font.put("###..#..#.#..#.###..#....#....", "P");
        font.put("###..#..#.#..#.###..#.#..#..#.", "R");
        font.put(".###.#....#.....##.....#.###..", "S");
        font.put("#..#.#..#.#..#.#..#.#..#..##..", "U");
        font.put("#...##...#.#.#...#....#....#..", "Y");
        font.put("####....#...#...#...#....####.", "Z");

        StringBuilder part2Res = new StringBuilder();
        for (int start = 0; start < width - 4; start += 5) {
            StringBuilder shape = new StringBuilder();
            for (int row = 0; row < height; row++) {
                for (int col = start; col < start + 5; col++) shape.append(screen[row][col] ? '#' : '.');
            }
            part2Res.append(font.getOrDefault(shape.toString(), "?"));
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

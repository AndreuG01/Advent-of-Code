import java.nio.file.*;
import java.util.*;

public class Day19 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static List<String> diagram;

    static char tile(int row, int col) {
        if (row >= 0 && row < diagram.size() && col >= 0 && col < diagram.get(row).length()) {
            return diagram.get(row).charAt(col);
        }
        return ' ';
    }

    public static void main(String[] args) throws Exception {
        // Not readText here: the spaces at the start of the first line matter
        diagram = Files.readString(Path.of(args[0])).lines().toList();

        StringBuilder part1Res = new StringBuilder();
        int part2Res = 0;

        int row = 0;
        int col = diagram.get(0).indexOf('|');
        int dRow = 1, dCol = 0;
        while (tile(row, col) != ' ') {
            char current = tile(row, col);
            if (Character.isLetter(current)) {
                part1Res.append(current);
            } else if (current == '+') {
                // Turn left or right, whichever side has a line
                int oldRow = dRow;
                if (tile(row + dCol, col + dRow) != ' ') {
                    dRow = dCol;
                    dCol = oldRow;
                } else {
                    dRow = -dCol;
                    dCol = -oldRow;
                }
            }
            row += dRow;
            col += dCol;
            part2Res++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

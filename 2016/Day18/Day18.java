import java.nio.file.*;
import java.util.*;

public class Day18 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int safeTiles(String firstRow, int numRows) {
        int width = firstRow.length();
        // One extra safe tile on each side, so the walls need no special case
        boolean[] row = new boolean[width + 2];
        boolean[] nextRow = new boolean[width + 2];
        for (int i = 0; i < width; i++) row[i + 1] = firstRow.charAt(i) == '^';

        int safe = 0;
        for (int r = 0; r < numRows; r++) {
            for (int i = 1; i <= width; i++) {
                if (!row[i]) safe += 1;
                // All four rules of the puzzle say the same: a tile is a trap when its
                // left and right tiles differ
                nextRow[i] = row[i - 1] != row[i + 1];
            }
            boolean[] previous = row;
            row = nextRow;
            nextRow = previous;
        }
        return safe;
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        // The example has fewer rows
        int rows = args[0].contains("example") ? 10 : 40;

        System.out.println("Part 1 res: " + safeTiles(fileContent, rows));
        System.out.println("Part 2 res: " + safeTiles(fileContent, 400000));
    }
}

import java.nio.file.*;
import java.util.*;

public class Day8 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int rows = fileContent.size();
        int columns = fileContent.get(0).length();
        char[][] trees = new char[rows][];
        for (int i = 0; i < rows; i++) trees[i] = fileContent.get(i).toCharArray();

        int[][] directions = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        int part1Res = 0;
        int part2Res = 0;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                boolean visible = false;
                int score = 1;
                for (int[] direction : directions) {
                    int seen = 0;
                    boolean reachesEdge = true;
                    int row = i + direction[0], column = j + direction[1];
                    while (row >= 0 && row < rows && column >= 0 && column < columns) {
                        seen += 1;
                        if (trees[row][column] >= trees[i][j]) {
                            reachesEdge = false;
                            break;
                        }
                        row += direction[0];
                        column += direction[1];
                    }
                    score *= seen;
                    if (reachesEdge) visible = true;
                }
                part2Res = Math.max(part2Res, score);
                if (visible) part1Res += 1;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

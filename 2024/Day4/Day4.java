import java.nio.file.*;
import java.util.*;

public class Day4 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // The letters found walking from (i, j) in the direction (di, dj), or "" if it leaves the grid
    static String wordAt(List<String> content, int i, int j, int di, int dj, int length) {
        StringBuilder word = new StringBuilder();
        for (int tmp = 0; tmp < length; tmp++) {
            int x = i + di * tmp, y = j + dj * tmp;
            if (x < 0 || y < 0 || x >= content.size() || y >= content.get(0).length()) return "";
            word.append(content.get(x).charAt(y));
        }
        return word.toString();
    }

    static int part1(List<String> content) {
        int[][] directions = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
        int res = 0;
        for (int i = 0; i < content.size(); i++) {
            for (int j = 0; j < content.get(0).length(); j++) {
                for (int[] d : directions) {
                    if (wordAt(content, i, j, d[0], d[1], 4).equals("XMAS")) res++;
                }
            }
        }
        return res;
    }

    static int part2(List<String> content) {
        int res = 0;
        for (int i = 1; i + 1 < content.size(); i++) {
            for (int j = 1; j + 1 < content.get(0).length(); j++) {
                // Both diagonals through the middle A have to read MAS or SAM
                String first = wordAt(content, i - 1, j - 1, 1, 1, 3);
                String second = wordAt(content, i - 1, j + 1, 1, -1, 3);
                if ((first.equals("MAS") || first.equals("SAM")) && (second.equals("MAS") || second.equals("SAM"))) res++;
            }
        }
        return res;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        System.out.println("Part 1 res: " + part1(fileContent));
        System.out.println("Part 2 res: " + part2(fileContent));
    }
}

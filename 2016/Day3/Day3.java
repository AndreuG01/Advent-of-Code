import java.nio.file.*;
import java.util.*;

public class Day3 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static boolean isTriangle(int a, int b, int c) {
        int[] sides = {a, b, c};
        Arrays.sort(sides);
        return sides[0] + sides[1] > sides[2];
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        List<int[]> rows = new ArrayList<>();
        for (String line : fileContent) {
            rows.add(Arrays.stream(line.trim().split("\\s+")).mapToInt(Integer::parseInt).toArray());
        }

        for (int[] row : rows) {
            if (isTriangle(row[0], row[1], row[2])) part1Res += 1;
        }

        // Part 2: every three rows hold three triangles, one per column
        for (int i = 0; i + 2 < rows.size(); i += 3) {
            for (int col = 0; col < 3; col++) {
                if (isTriangle(rows.get(i)[col], rows.get(i + 1)[col], rows.get(i + 2)[col])) part2Res += 1;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day2 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        int part1Res = 0;
        int part2Res = 0;

        for (String line : readLines(args[0])) {
            int[] row = Arrays.stream(line.trim().split("\\s+")).mapToInt(Integer::parseInt).toArray();
            part1Res += Arrays.stream(row).max().getAsInt() - Arrays.stream(row).min().getAsInt();
            for (int a : row) {
                for (int b : row) {
                    if (a != b && a % b == 0) part2Res += a / b;
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

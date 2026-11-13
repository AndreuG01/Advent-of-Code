import java.nio.file.*;
import java.util.*;

public class Day11 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // (x, y) = num_stones --> num_stones generated if stone with id x is splitted y times
    static Map<String, Long> allSplits = new HashMap<>();

    static long recursiveSolve(long stone, int numTimes) {
        String key = stone + "," + numTimes;
        Long known = allSplits.get(key);
        if (known != null) return known;

        String digits = Long.toString(stone);
        long res;
        if (numTimes == 0) {
            res = 1;
        } else if (stone == 0) {
            res = recursiveSolve(1, numTimes - 1);
        } else if (digits.length() % 2 == 0) {
            int half = digits.length() / 2;
            res = recursiveSolve(Long.parseLong(digits.substring(0, half)), numTimes - 1)
                + recursiveSolve(Long.parseLong(digits.substring(half)), numTimes - 1);
        } else {
            res = recursiveSolve(stone * 2024, numTimes - 1);
        }

        allSplits.put(key, res);
        return res;
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        long part1Res = 0;
        long part2Res = 0;
        for (String stone : fileContent.split(" ")) {
            part1Res += recursiveSolve(Long.parseLong(stone), 25);
            part2Res += recursiveSolve(Long.parseLong(stone), 75);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

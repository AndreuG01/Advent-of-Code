import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Day13 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // Number of presses of each button, or {0, 0} if the prize can't be reached with whole presses
    static long[] solve(long a1, long b1, long a2, long b2, long A, long B) {
        long top = b1 * B - b2 * A;
        long bottom = b1 * a2 - b2 * a1;
        if (top % bottom != 0) return new long[] {0, 0};
        long x = top / bottom;
        if ((A - a1 * x) % b1 != 0) return new long[] {0, 0};
        return new long[] {x, (A - a1 * x) / b1};
    }

    // The two numbers of "Button A: X+94, Y+34" or "Prize: X=8400, Y=5400"
    static long[] readValues(String line) {
        Matcher number = Pattern.compile("\\d+").matcher(line);
        number.find();
        long first = Long.parseLong(number.group());
        number.find();
        return new long[] {first, Long.parseLong(number.group())};
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        long part1Res = 0;
        long part2Res = 0;
        for (int i = 0; i + 2 < fileContent.size(); i += 4) {
            long[] a = readValues(fileContent.get(i));
            long[] b = readValues(fileContent.get(i + 1));
            long[] prize = readValues(fileContent.get(i + 2));

            long[] presses = solve(a[0], b[0], a[1], b[1], prize[0], prize[1]);
            part1Res += presses[0] * 3 + presses[1];
            long[] newPresses = solve(a[0], b[0], a[1], b[1], prize[0] + 10000000000000L, prize[1] + 10000000000000L);
            part2Res += newPresses[0] * 3 + newPresses[1];
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

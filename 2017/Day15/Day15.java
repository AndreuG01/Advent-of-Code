import java.nio.file.*;
import java.util.*;

public class Day15 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final long FACTOR_A = 16807;
    static final long FACTOR_B = 48271;
    static final long DIVISOR = 2147483647;
    static final long LOW_BITS = 0xFFFF;

    static int judge(long startA, long startB, int pairs, int multipleA, int multipleB) {
        long a = startA, b = startB;
        int matches = 0;
        for (int i = 0; i < pairs; i++) {
            do a = a * FACTOR_A % DIVISOR; while (a % multipleA != 0);
            do b = b * FACTOR_B % DIVISOR; while (b % multipleB != 0);
            if ((a & LOW_BITS) == (b & LOW_BITS)) matches++;
        }
        return matches;
    }

    public static void main(String[] args) throws Exception {
        List<String> lines = readLines(args[0]);
        long startA = Long.parseLong(lines.get(0).substring(lines.get(0).lastIndexOf(' ') + 1));
        long startB = Long.parseLong(lines.get(1).substring(lines.get(1).lastIndexOf(' ') + 1));

        int part1Res = judge(startA, startB, 40000000, 1, 1);
        // Part 2: each generator only hands over multiples of 4 and 8
        int part2Res = judge(startA, startB, 5000000, 4, 8);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

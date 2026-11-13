import java.nio.file.*;
import java.util.*;

public class Day7 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static long concatenate(long a, long b) {
        long shift = 1;
        while (shift <= b) shift *= 10;
        return a * shift + b;
    }

    // No operation makes the value smaller, so stop as soon as it passes the target
    static boolean betterAlternative(long target, long[] values, int idx, long current, boolean extraOp) {
        if (current > target) return false;
        if (idx == values.length) return current == target;
        if (betterAlternative(target, values, idx + 1, current + values[idx], extraOp)) return true;
        if (betterAlternative(target, values, idx + 1, current * values[idx], extraOp)) return true;
        return extraOp && betterAlternative(target, values, idx + 1, concatenate(current, values[idx]), extraOp);
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        long part1Res = 0;
        long part2Res = 0;
        for (String line : fileContent) {
            String[] parts = line.split(": ");
            long target = Long.parseLong(parts[0]);
            long[] vals = Arrays.stream(parts[1].split(" ")).mapToLong(Long::parseLong).toArray();
            if (betterAlternative(target, vals, 1, vals[0], false)) part1Res += target;
            if (betterAlternative(target, vals, 1, vals[0], true)) part2Res += target;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

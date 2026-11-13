import java.nio.file.*;
import java.util.*;

public class Day20 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        long part2Res = 0;

        // The example uses a smaller range of addresses
        long maxIp = args[0].contains("example") ? 9 : 4294967295L;

        List<long[]> ranges = new ArrayList<>();
        for (String line : fileContent) {
            String[] parts = line.split("-");
            ranges.add(new long[] {Long.parseLong(parts[0]), Long.parseLong(parts[1])});
        }
        ranges.sort(Comparator.comparingLong((long[] range) -> range[0]).thenComparingLong(range -> range[1]));

        long lowest = -1;
        long nextFree = 0;  // lowest address not blocked by the ranges seen so far
        for (long[] range : ranges) {
            if (range[0] > nextFree) {
                if (lowest == -1) lowest = nextFree;
                part2Res += range[0] - nextFree;
            }
            nextFree = Math.max(nextFree, range[1] + 1);
        }

        part2Res += Math.max(0, maxIp + 1 - nextFree);
        long part1Res = lowest == -1 ? nextFree : lowest;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day5 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int countSteps(int[] start, boolean strange) {
        int[] offsets = start.clone();
        int position = 0;
        int steps = 0;
        while (position >= 0 && position < offsets.length) {
            int jump = offsets[position];
            offsets[position] += strange && jump >= 3 ? -1 : 1;
            position += jump;
            steps++;
        }
        return steps;
    }

    public static void main(String[] args) throws Exception {
        int[] offsets = readLines(args[0]).stream().mapToInt(Integer::parseInt).toArray();

        int part1Res = countSteps(offsets, false);
        int part2Res = countSteps(offsets, true);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

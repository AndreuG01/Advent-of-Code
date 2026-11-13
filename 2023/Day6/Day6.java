import java.nio.file.*;
import java.util.*;

public class Day6 {
    static long computeCombinations(long time, long distance) {
        long combinations = 0;
        for (long j = 0; j <= time; j++) {
            if (j * (time - j) > distance) combinations++;
        }
        return combinations;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        String[] times = fileContent.get(0).split(" +");
        String[] distances = fileContent.get(1).split(" +");

        long part1Res = 1;
        String timePart2 = "";
        String distancePart2 = "";
        for (int i = 1; i < times.length; i++) {  // Position 0 has the label
            part1Res *= computeCombinations(Long.parseLong(times[i]), Long.parseLong(distances[i]));
            timePart2 += times[i];
            distancePart2 += distances[i];
        }
        long part2Res = computeCombinations(Long.parseLong(timePart2), Long.parseLong(distancePart2));

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

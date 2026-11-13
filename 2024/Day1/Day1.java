import java.nio.file.*;
import java.util.*;

public class Day1 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        List<Long> leftNums = new ArrayList<>();
        List<Long> rightNums = new ArrayList<>();
        for (String line : fileContent) {
            String[] parsedLine = line.trim().split("\\s+");
            leftNums.add(Long.parseLong(parsedLine[0]));
            rightNums.add(Long.parseLong(parsedLine[1]));
        }
        Collections.sort(leftNums);
        Collections.sort(rightNums);

        Map<Long, Long> rightCounter = new HashMap<>();
        for (long num : rightNums) rightCounter.merge(num, 1L, Long::sum);

        long part1Res = 0;
        long part2Res = 0;
        for (int i = 0; i < leftNums.size(); i++) {
            part1Res += Math.abs(rightNums.get(i) - leftNums.get(i));
            part2Res += leftNums.get(i) * rightCounter.getOrDefault(leftNums.get(i), 0L);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

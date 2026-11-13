import java.nio.file.*;
import java.util.*;

public class Day6 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        StringBuilder part1Res = new StringBuilder();
        StringBuilder part2Res = new StringBuilder();

        for (int col = 0; col < fileContent.get(0).length(); col++) {
            Map<Character, Integer> counts = new TreeMap<>();
            for (String line : fileContent) counts.merge(line.charAt(col), 1, Integer::sum);

            part1Res.append(Collections.max(counts.entrySet(), Map.Entry.comparingByValue()).getKey());
            part2Res.append(Collections.min(counts.entrySet(), Map.Entry.comparingByValue()).getKey());
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day19 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        String[] patterns = fileContent.get(0).split(", ");

        long part1Res = 0;
        long part2Res = 0;
        for (String design : fileContent.subList(2, fileContent.size())) {
            // ways[i] counts the arrangements of the design from position i on. Every
            // arrangement starts with some towel that matches the beginning, followed
            // by any arrangement of what is left.
            long[] ways = new long[design.length() + 1];
            ways[design.length()] = 1;
            for (int i = design.length() - 1; i >= 0; i--) {
                for (String pattern : patterns) {
                    if (design.startsWith(pattern, i)) ways[i] += ways[i + pattern.length()];
                }
            }
            if (ways[0] > 0) part1Res++;
            part2Res += ways[0];
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

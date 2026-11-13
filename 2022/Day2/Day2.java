import java.nio.file.*;
import java.util.*;

public class Day2 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        // PART 1: X, Y, Z are rock, paper, scissors. PART 2: X -> lose, Y -> draw, Z -> win
        Map<String, Integer> scores1 = Map.of("A X", 4, "A Y", 8, "A Z", 3, "B X", 1, "B Y", 5, "B Z", 9, "C X", 7, "C Y", 2, "C Z", 6);
        Map<String, Integer> scores2 = Map.of("A X", 3, "A Y", 4, "A Z", 8, "B X", 1, "B Y", 5, "B Z", 9, "C X", 2, "C Y", 6, "C Z", 7);

        for (String line : fileContent) {
            part1Res += scores1.get(line);
            part2Res += scores2.get(line);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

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
        String fileContent = readText(args[0]);

        List<Integer> calories = new ArrayList<>();
        for (String elf : fileContent.split("\n\n")) {
            calories.add(elf.lines().mapToInt(Integer::parseInt).sum());
        }
        calories.sort(Comparator.reverseOrder());

        int part1Res = calories.get(0);
        int part2Res = calories.get(0) + calories.get(1) + calories.get(2);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

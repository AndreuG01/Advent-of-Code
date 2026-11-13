import java.nio.file.*;
import java.util.*;

public class Day4 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        int part1Res = 0;
        int part2Res = 0;

        for (String line : readLines(args[0])) {
            String[] words = line.split(" ");
            if (new HashSet<>(Arrays.asList(words)).size() == words.length) part1Res++;

            // Anagrams have the same letters once sorted
            Set<String> sortedWords = new HashSet<>();
            for (String word : words) {
                char[] letters = word.toCharArray();
                Arrays.sort(letters);
                sortedWords.add(new String(letters));
            }
            if (sortedWords.size() == words.length) part2Res++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

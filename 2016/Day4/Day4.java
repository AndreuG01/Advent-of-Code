import java.nio.file.*;
import java.util.*;

public class Day4 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static String checksum(String name) {
        Map<Character, Integer> counts = new TreeMap<>();
        for (char letter : name.toCharArray()) {
            if (letter != '-') counts.merge(letter, 1, Integer::sum);
        }
        List<Character> letters = new ArrayList<>(counts.keySet());
        // Most common letters first, ties in alphabetical order (the sort is stable)
        letters.sort((a, b) -> counts.get(b) - counts.get(a));
        StringBuilder res = new StringBuilder();
        for (int i = 0; i < Math.min(5, letters.size()); i++) res.append(letters.get(i));
        return res.toString();
    }

    static String decrypt(String name, int sector) {
        StringBuilder res = new StringBuilder();
        for (char c : name.toCharArray()) {
            res.append(c == '-' ? ' ' : (char) ((c - 'a' + sector) % 26 + 'a'));
        }
        return res.toString();
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        for (String line : fileContent) {
            // e.g. "aaaaa-bbb-z-y-x-123[abxyz]"
            int dash = line.lastIndexOf('-');
            int bracket = line.indexOf('[');
            String name = line.substring(0, dash);
            int sector = Integer.parseInt(line.substring(dash + 1, bracket));
            String expected = line.substring(bracket + 1, line.length() - 1);

            if (checksum(name).equals(expected)) {
                part1Res += sector;
                if (decrypt(name, sector).contains("northpole")) part2Res = sector;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

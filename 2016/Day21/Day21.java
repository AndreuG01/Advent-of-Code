import java.nio.file.*;
import java.util.*;

public class Day21 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static String rotateLeft(String chars, int steps) {
        int shift = Math.floorMod(steps, chars.length());
        return chars.substring(shift) + chars.substring(0, shift);
    }

    static String rotateOnLetter(String chars, char letter) {
        int index = chars.indexOf(letter);
        int steps = 1 + index + (index >= 4 ? 1 : 0);
        return rotateLeft(chars, -steps);
    }

    static String swap(String chars, int x, int y) {
        char[] letters = chars.toCharArray();
        char first = letters[x];
        letters[x] = letters[y];
        letters[y] = first;
        return new String(letters);
    }

    static String moveLetter(String chars, int x, int y) {
        StringBuilder res = new StringBuilder(chars);
        char letter = res.charAt(x);
        res.deleteCharAt(x);
        res.insert(y, letter);
        return res.toString();
    }

    static String apply(String chars, String[] words) {
        if (words[0].equals("swap") && words[1].equals("position")) {
            return swap(chars, Integer.parseInt(words[2]), Integer.parseInt(words[5]));
        } else if (words[0].equals("swap")) {
            return swap(chars, chars.indexOf(words[2]), chars.indexOf(words[5]));
        } else if (words[0].equals("rotate") && words[1].equals("based")) {
            return rotateOnLetter(chars, words[6].charAt(0));
        } else if (words[0].equals("rotate")) {
            int steps = Integer.parseInt(words[2]);
            return rotateLeft(chars, words[1].equals("left") ? steps : -steps);
        } else if (words[0].equals("reverse")) {
            int x = Integer.parseInt(words[2]), y = Integer.parseInt(words[4]);
            String middle = new StringBuilder(chars.substring(x, y + 1)).reverse().toString();
            return chars.substring(0, x) + middle + chars.substring(y + 1);
        }
        return moveLetter(chars, Integer.parseInt(words[2]), Integer.parseInt(words[5]));
    }

    static String undo(String chars, String[] words) {
        if (words[0].equals("rotate") && words[1].equals("based")) {
            // No direct inverse: look for the rotation that would have given this
            for (int steps = 0; steps < chars.length(); steps++) {
                String candidate = rotateLeft(chars, steps);
                if (rotateOnLetter(candidate, words[6].charAt(0)).equals(chars)) return candidate;
            }
        } else if (words[0].equals("rotate")) {
            int steps = Integer.parseInt(words[2]);
            return rotateLeft(chars, words[1].equals("left") ? -steps : steps);
        } else if (words[0].equals("move")) {
            return moveLetter(chars, Integer.parseInt(words[5]), Integer.parseInt(words[2]));
        }
        return apply(chars, words);  // swaps and reversals undo themselves
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        // The example scrambles a shorter password
        boolean isExample = args[0].contains("example");
        String part1Res = isExample ? "abcde" : "abcdefgh";
        String part2Res = isExample ? "decab" : "fbgdceah";

        for (String line : fileContent) part1Res = apply(part1Res, line.split(" "));
        for (int i = fileContent.size() - 1; i >= 0; i--) part2Res = undo(part2Res, fileContent.get(i).split(" "));

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day9 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        int depth = 0;
        boolean inGarbage = false;
        for (int i = 0; i < fileContent.length(); i++) {
            char c = fileContent.charAt(i);
            if (inGarbage) {
                if (c == '!') {
                    i++;  // skip the canceled character
                } else if (c == '>') {
                    inGarbage = false;
                } else {
                    part2Res++;
                }
            } else if (c == '<') {
                inGarbage = true;
            } else if (c == '{') {
                depth++;
                part1Res += depth;
            } else if (c == '}') {
                depth--;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

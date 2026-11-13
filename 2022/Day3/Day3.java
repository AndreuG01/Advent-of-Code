import java.nio.file.*;
import java.util.*;

public class Day3 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int priority(char repeated) {
        if (repeated >= 'a' && repeated <= 'z') return repeated - 'a' + 1;
        return repeated - 'A' + 1 + 26;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        for (String s : fileContent) {
            String c1 = s.substring(0, s.length() / 2);
            String c2 = s.substring(s.length() / 2);
            for (char c : c1.toCharArray()) {
                if (c2.indexOf(c) != -1) {
                    part1Res += priority(c);
                    break;
                }
            }
        }

        for (int i = 0; i < fileContent.size(); i += 3) {
            for (char c : fileContent.get(i).toCharArray()) {
                if (fileContent.get(i + 1).indexOf(c) != -1 && fileContent.get(i + 2).indexOf(c) != -1) {
                    part2Res += priority(c);
                    break;
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day1 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int captcha(String digits, int distance) {
        int total = 0;
        for (int i = 0; i < digits.length(); i++) {
            if (digits.charAt(i) == digits.charAt((i + distance) % digits.length())) {  // the list is circular
                total += digits.charAt(i) - '0';
            }
        }
        return total;
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        int part1Res = captcha(fileContent, 1);
        int part2Res = captcha(fileContent, fileContent.length() / 2);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

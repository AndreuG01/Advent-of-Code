import java.nio.file.*;
import java.util.*;
import java.util.regex.*;

public class Day3 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        long part1Res = 0;
        long part2Res = 0;
        boolean doOperation = true;

        Matcher match = Pattern.compile("(do\\(\\))|(mul\\((\\d{1,3}),(\\d{1,3})\\))|(don't\\(\\))").matcher(fileContent);
        while (match.find()) {
            if (match.group(1) != null) {
                doOperation = true;
            } else if (match.group(2) != null) {
                long num1 = Long.parseLong(match.group(3));
                long num2 = Long.parseLong(match.group(4));
                part1Res += num1 * num2;
                if (doOperation) part2Res += num1 * num2;
            } else {
                doOperation = false;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

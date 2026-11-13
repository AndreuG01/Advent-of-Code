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
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;

        for (String line : fileContent) {
            String[] nums = line.split("[-,]");
            int a1 = Integer.parseInt(nums[0]), a2 = Integer.parseInt(nums[1]);
            int b1 = Integer.parseInt(nums[2]), b2 = Integer.parseInt(nums[3]);
            if ((b1 >= a1 && b2 <= a2) || (a1 >= b1 && a2 <= b2)) part1Res += 1;
            if (!(a2 < b1 || a1 > b2)) part2Res += 1;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

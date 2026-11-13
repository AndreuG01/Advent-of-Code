import java.nio.file.*;
import java.util.*;

public class Day2 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static boolean isValid1(List<Integer> nums) {
        // Valid if all increasing or decreasing, that is, all differences are positive or negative
        boolean allPositive = true, allNegative = true, allSmall = true;
        for (int i = 1; i < nums.size(); i++) {
            int diff = nums.get(i) - nums.get(i - 1);
            if (diff <= 0) allPositive = false;
            if (diff >= 0) allNegative = false;
            if (Math.abs(diff) < 1 || Math.abs(diff) > 3) allSmall = false;
        }
        return (allPositive || allNegative) && allSmall;
    }

    static boolean isValid2(List<Integer> nums) {
        for (int i = 0; i < nums.size(); i++) {
            List<Integer> tmp = new ArrayList<>(nums);
            tmp.remove(i);
            if (isValid1(tmp)) return true;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        int part1Res = 0;
        int part2Res = 0;
        for (String line : fileContent) {
            List<Integer> lineNums = new ArrayList<>();
            for (String num : line.split(" ")) lineNums.add(Integer.parseInt(num));
            if (isValid1(lineNums)) part1Res++;
            if (isValid2(lineNums)) part2Res++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day1 {
    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        String[] digits = {"one", "two", "three", "four", "five", "six", "seven", "eight", "nine"};

        long part1Res = 0;
        long part2Res = 0;

        for (String line : fileContent) {
            List<Integer> nums1 = new ArrayList<>();
            List<Integer> nums2 = new ArrayList<>();
            for (int pos = 0; pos < line.length(); pos++) {
                if (Character.isDigit(line.charAt(pos))) {
                    nums1.add(line.charAt(pos) - '0');
                    nums2.add(line.charAt(pos) - '0');
                }
                for (int digit = 0; digit < digits.length; digit++) {
                    if (line.startsWith(digits[digit], pos)) nums2.add(digit + 1);
                }
            }
            if (!nums1.isEmpty()) part1Res += nums1.get(0) * 10 + nums1.get(nums1.size() - 1);
            if (!nums2.isEmpty()) part2Res += nums2.get(0) * 10 + nums2.get(nums2.size() - 1);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day4 {
    static List<String> numbers(String text) {
        return Arrays.asList(text.strip().split(" +"));
    }

    public static void main(String[] args) throws Exception {
        List<String> lines = Files.readString(Path.of(args[0])).strip().lines().toList();

        long part1Res = 0;
        long part2Res = 0;
        long[] copies = new long[lines.size()];  // copies[i] = how many instances of card i we have
        Arrays.fill(copies, 1);

        for (int i = 0; i < lines.size(); i++) {
            String[] nums = lines.get(i).split(":")[1].split("\\|");
            List<String> winNums = numbers(nums[0]);
            List<String> myNums = numbers(nums[1]);

            int points = 0;
            for (String num : myNums) {
                if (winNums.contains(num)) points++;
            }
            if (points > 0) part1Res += 1L << (points - 1);

            // Every instance of this card wins one copy of each of the next cards
            for (int j = i + 1; j < Math.min(i + 1 + points, lines.size()); j++) {
                copies[j] += copies[i];
            }
            part2Res += copies[i];
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day9 {
    static boolean allZero(List<Long> sequence) {
        for (long num : sequence) {
            if (num != 0) return false;
        }
        return true;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        long part1Res = 0;
        long part2Res = 0;

        for (String line : fileContent) {
            List<Long> nums = new ArrayList<>();
            for (String val : line.split(" ")) nums.add(Long.parseLong(val));

            List<List<Long>> sequences = new ArrayList<>();
            sequences.add(nums);
            while (!allZero(sequences.get(sequences.size() - 1))) {
                List<Long> last = sequences.get(sequences.size() - 1);
                List<Long> curr = new ArrayList<>();
                for (int i = 1; i < last.size(); i++) curr.add(last.get(i) - last.get(i - 1));
                sequences.add(curr);
            }

            // Extrapolating forwards and backwards, from the bottom row to the top one
            long forwards = 0;
            long backwards = 0;
            for (int i = sequences.size() - 2; i >= 0; i--) {
                List<Long> sequence = sequences.get(i);
                forwards = sequence.get(sequence.size() - 1) + forwards;
                backwards = sequence.get(0) - backwards;
            }
            part1Res += forwards;
            part2Res += backwards;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

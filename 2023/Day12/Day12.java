import java.nio.file.*;
import java.util.*;

public class Day12 {
    // Dynamic programming: ways[pos][group] = ways to place combinations[group:] in arrangement[pos:]
    static long countArrangements(String arrangement, List<Integer> combinations) {
        int length = arrangement.length();
        int groups = combinations.size();
        long[][] ways = new long[length + 2][groups + 1];
        ways[length][groups] = 1;
        ways[length + 1][groups] = 1;

        for (int pos = length - 1; pos >= 0; pos--) {
            for (int group = groups; group >= 0; group--) {
                long res = 0;
                if (arrangement.charAt(pos) != '#') res += ways[pos + 1][group];  // This spring can be operational

                if (arrangement.charAt(pos) != '.' && group < groups) {  // A group can start here
                    int end = pos + combinations.get(group);
                    boolean fits = end <= length && !arrangement.substring(pos, end).contains(".");
                    if (fits && (end == length || arrangement.charAt(end) != '#')) {
                        res += ways[end + 1][group + 1];  // One operational spring after the group
                    }
                }
                ways[pos][group] = res;
            }
        }
        return ways[0][0];
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();

        long part1Res = 0;
        long part2Res = 0;

        for (String line : fileContent) {
            String arrangement = line.split(" ")[0];
            List<Integer> combinations = new ArrayList<>();
            for (String num : line.split(" ")[1].split(",")) combinations.add(Integer.parseInt(num));

            part1Res += countArrangements(arrangement, combinations);

            // Part 2: five copies of the row, joined by ?
            String unfolded = String.join("?", Collections.nCopies(5, arrangement));
            List<Integer> unfoldedCombinations = new ArrayList<>();
            for (int i = 0; i < 5; i++) unfoldedCombinations.addAll(combinations);
            part2Res += countArrangements(unfolded, unfoldedCombinations);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

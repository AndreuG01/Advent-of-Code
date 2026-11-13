import java.nio.file.*;
import java.util.*;

public class Day1 {
    public static void main(String[] args) throws Exception {
        List<Long> entries = new ArrayList<>();
        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) entries.add(Long.parseLong(line));
        Set<Long> seen = new HashSet<>(entries);

        long part1Res = 0;
        long part2Res = 0;

        // For each entry, the one that completes 2020 is known: just check if it exists
        for (int i = 0; i < entries.size(); i++) {
            long a = entries.get(i);
            if (seen.contains(2020 - a)) part1Res = a * (2020 - a);
            for (int j = i + 1; j < entries.size(); j++) {
                long b = entries.get(j);
                if (seen.contains(2020 - a - b)) part2Res = a * b * (2020 - a - b);
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

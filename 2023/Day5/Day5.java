import java.nio.file.*;
import java.util.*;

public class Day5 {
    static long seedLocation(long seed, List<List<long[]>> maps) {
        for (List<long[]> currMap : maps) {
            for (long[] mapping : currMap) {
                if (mapping[1] <= seed && seed < mapping[1] + mapping[2]) {
                    seed += mapping[0] - mapping[1];
                    break;
                }
            }
        }
        return seed;
    }

    // Cut every {start, end} range into the pieces each mapping moves. Whatever no
    // mapping touches stays where it is
    static List<long[]> mapRanges(List<long[]> ranges, List<long[]> currMap) {
        List<long[]> moved = new ArrayList<>();
        for (long[] mapping : currMap) {
            long offset = mapping[0] - mapping[1];
            List<long[]> remaining = new ArrayList<>();
            for (long[] range : ranges) {
                long overlapStart = Math.max(range[0], mapping[1]);
                long overlapEnd = Math.min(range[1], mapping[1] + mapping[2]);
                if (overlapStart >= overlapEnd) {
                    remaining.add(range);
                    continue;
                }
                moved.add(new long[]{overlapStart + offset, overlapEnd + offset});
                if (range[0] < overlapStart) remaining.add(new long[]{range[0], overlapStart});
                if (overlapEnd < range[1]) remaining.add(new long[]{overlapEnd, range[1]});
            }
            ranges = remaining;
        }
        moved.addAll(ranges);
        return moved;
    }

    public static void main(String[] args) throws Exception {
        String[] blocks = Files.readString(Path.of(args[0])).strip().split("\n\n");

        List<Long> seeds = new ArrayList<>();
        for (String num : blocks[0].split(": ")[1].split(" ")) seeds.add(Long.parseLong(num));

        // Every map is a list of {destination start, source start, length}
        List<List<long[]>> maps = new ArrayList<>();
        for (int i = 1; i < blocks.length; i++) {
            List<long[]> currMap = new ArrayList<>();
            String[] lines = blocks[i].split("\n");
            for (int j = 1; j < lines.length; j++) {
                String[] nums = lines[j].split(" ");
                currMap.add(new long[]{Long.parseLong(nums[0]), Long.parseLong(nums[1]), Long.parseLong(nums[2])});
            }
            maps.add(currMap);
        }

        long part1Res = Long.MAX_VALUE;
        for (long seed : seeds) part1Res = Math.min(part1Res, seedLocation(seed, maps));

        // Part 2: the seeds line is made of (start, length) pairs
        List<long[]> ranges = new ArrayList<>();
        for (int i = 0; i < seeds.size(); i += 2) {
            ranges.add(new long[]{seeds.get(i), seeds.get(i) + seeds.get(i + 1)});
        }
        for (List<long[]> currMap : maps) ranges = mapRanges(ranges, currMap);

        long part2Res = Long.MAX_VALUE;
        for (long[] range : ranges) part2Res = Math.min(part2Res, range[0]);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day9 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    // Free cells are -1, the rest hold the id of their file
    static long checksum(int[] disk) {
        long res = 0;
        for (int i = 0; i < disk.length; i++) {
            if (disk[i] != -1) res += (long) i * disk[i];
        }
        return res;
    }

    static long part1(int[] original) {
        int[] disk = original.clone();
        int left = 0, right = disk.length - 1;
        while (true) {
            while (left < disk.length && disk[left] != -1) left++;
            while (right > 0 && disk[right] == -1) right--;
            if (left >= right) break;
            disk[left] = disk[right];
            disk[right] = -1;
        }
        return checksum(disk);
    }

    static long part2(int[] original, List<int[]> slotsAvailable, List<int[]> numsAvailable) {
        int[] disk = original.clone();
        for (int i = numsAvailable.size() - 1; i >= 0; i--) {
            int[] currNum = numsAvailable.get(i);
            for (int j = 0; j < slotsAvailable.size(); j++) {
                int[] currSlot = slotsAvailable.get(j);
                if (currSlot[0] == 0 && currSlot[1] == 0) continue;
                if (currNum[0] <= currSlot[0]) break;
                if (currNum[1] <= currSlot[1]) {
                    int addNum = disk[currNum[0]];
                    for (int tmp = 0; tmp < currNum[1]; tmp++) {
                        disk[currSlot[0] + tmp] = addNum;
                        disk[currNum[0] + tmp] = -1;
                    }
                    if (currNum[1] == currSlot[1]) {
                        slotsAvailable.set(j, new int[] {0, 0});
                    } else {
                        currSlot[0] += currNum[1];
                        currSlot[1] -= currNum[1];
                        slotsAvailable.add(currNum);
                    }
                    break;
                }
            }
        }
        return checksum(disk);
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        List<Integer> cells = new ArrayList<>();
        List<int[]> slotsAvailable = new ArrayList<>();  // {start, length}
        List<int[]> numsAvailable = new ArrayList<>();
        for (int i = 0; i < fileContent.length(); i++) {
            int length = fileContent.charAt(i) - '0';
            if (length == 0) continue;
            if (i % 2 == 0) numsAvailable.add(new int[] {cells.size(), length});
            else slotsAvailable.add(new int[] {cells.size(), length});
            for (int tmp = 0; tmp < length; tmp++) cells.add(i % 2 == 0 ? i / 2 : -1);
        }
        int[] disk = cells.stream().mapToInt(Integer::intValue).toArray();

        System.out.println("Part 1 res: " + part1(disk));
        System.out.println("Part 2 res: " + part2(disk, slotsAvailable, numsAvailable));
    }
}

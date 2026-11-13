import java.nio.file.*;
import java.util.*;

public class Day3 {
    static boolean isPart(char c) {
        return c != '.' && !Character.isDigit(c);
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = Files.readString(Path.of(args[0])).strip().lines().toList();
        int numRows = fileContent.size();
        int numCols = fileContent.get(0).length();

        long part1Res = 0;
        long part2Res = 0;
        Map<Integer, List<Long>> gearInfo = new HashMap<>();

        for (int i = 0; i < numRows; i++) {
            String line = fileContent.get(i);
            int j = 0;
            while (j < numCols) {
                if (!Character.isDigit(line.charAt(j))) {
                    j++;
                    continue;
                }
                int start = j;
                while (j < numCols && Character.isDigit(line.charAt(j))) j++;
                int end = j - 1;
                long num = Long.parseLong(line.substring(start, end + 1));

                // Look at every cell around the number
                boolean isPartNumber = false;
                for (int row = i - 1; row <= i + 1; row++) {
                    for (int col = start - 1; col <= end + 1; col++) {
                        if (row < 0 || row >= numRows || col < 0 || col >= numCols) continue;
                        if (row == i && col >= start && col <= end) continue;
                        char sym = fileContent.get(row).charAt(col);
                        isPartNumber = isPartNumber || isPart(sym);
                        if (sym == '*') gearInfo.computeIfAbsent(row * numCols + col, key -> new ArrayList<>()).add(num);
                    }
                }
                if (isPartNumber) part1Res += num;
            }
        }

        for (List<Long> val : gearInfo.values()) {
            if (val.size() == 2) part2Res += val.get(0) * val.get(1);
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

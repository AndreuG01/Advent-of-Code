import java.nio.file.*;
import java.util.*;

public class Day23 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    record Elf(int row, int column) {
        Elf moved(int[] offset) {
            return new Elf(row + offset[0], column + offset[1]);
        }
    }

    // N, S, W, E, each with the three positions it needs free
    static final int[][][] DIRECTIONS = {
        {{-1, -1}, {-1, 0}, {-1, 1}},
        {{1, -1}, {1, 0}, {1, 1}},
        {{-1, -1}, {0, -1}, {1, -1}},
        {{-1, 1}, {0, 1}, {1, 1}}
    };

    static boolean anyElf(Set<Elf> elves, Elf elf, int[][] offsets) {
        for (int[] offset : offsets) {
            if (elves.contains(elf.moved(offset))) return true;
        }
        return false;
    }

    // Plays one round. Returns if any elf moved.
    static boolean playRound(Set<Elf> elves, int round) {
        Map<Elf, List<Elf>> proposals = new HashMap<>();
        for (Elf elf : elves) {
            boolean alone = true;
            for (int[][] direction : DIRECTIONS) {
                if (anyElf(elves, elf, direction)) alone = false;
            }
            if (alone) continue;

            for (int k = 0; k < 4; k++) {
                int[][] direction = DIRECTIONS[(round + k) % 4];
                if (!anyElf(elves, elf, direction)) {
                    proposals.computeIfAbsent(elf.moved(direction[1]), key -> new ArrayList<>()).add(elf);
                    break;
                }
            }
        }

        boolean moved = false;
        for (Map.Entry<Elf, List<Elf>> proposal : proposals.entrySet()) {
            if (proposal.getValue().size() == 1) {
                elves.remove(proposal.getValue().get(0));
                elves.add(proposal.getKey());
                moved = true;
            }
        }
        return moved;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        Set<Elf> elves = new HashSet<>();
        for (int row = 0; row < fileContent.size(); row++) {
            for (int column = 0; column < fileContent.get(row).length(); column++) {
                if (fileContent.get(row).charAt(column) == '#') elves.add(new Elf(row, column));
            }
        }

        int part1Res = 0;
        int round = 0;
        while (playRound(elves, round)) {
            round += 1;
            if (round == 10) {
                int minRow = Integer.MAX_VALUE, maxRow = Integer.MIN_VALUE, minColumn = Integer.MAX_VALUE, maxColumn = Integer.MIN_VALUE;
                for (Elf elf : elves) {
                    minRow = Math.min(minRow, elf.row());
                    maxRow = Math.max(maxRow, elf.row());
                    minColumn = Math.min(minColumn, elf.column());
                    maxColumn = Math.max(maxColumn, elf.column());
                }
                part1Res = (maxRow - minRow + 1) * (maxColumn - minColumn + 1) - elves.size();
            }
        }
        int part2Res = round + 1;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

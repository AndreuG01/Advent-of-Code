import java.nio.file.*;
import java.util.*;

public class Day17 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static List<Long> program = new ArrayList<>();

    static long combo(long operand, long a, long b, long c) {
        if (operand == 4) return a;
        if (operand == 5) return b;
        if (operand == 6) return c;
        return operand;
    }

    static long divide(long a, long shift) {
        return shift >= 63 ? 0 : a >> shift;
    }

    static List<Long> run(long registerA, long registerB, long registerC) {
        int instructionCounter = 0;
        List<Long> outputs = new ArrayList<>();
        while (instructionCounter < program.size()) {
            long opcode = program.get(instructionCounter);
            long operand = program.get(instructionCounter + 1);
            long value = combo(operand, registerA, registerB, registerC);
            if (opcode == 0) {
                registerA = divide(registerA, value);
            } else if (opcode == 1) {
                registerB ^= operand;
            } else if (opcode == 2) {
                registerB = value % 8;
            } else if (opcode == 3) {
                if (registerA != 0) {
                    instructionCounter = (int) operand;
                    continue;
                }
            } else if (opcode == 4) {
                registerB ^= registerC;
            } else if (opcode == 5) {
                outputs.add(value % 8);
            } else if (opcode == 6) {
                registerB = divide(registerA, value);
            } else {
                registerC = divide(registerA, value);
            }
            instructionCounter += 2;
        }
        return outputs;
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        long registerA = Long.parseLong(fileContent.get(0).split(": ")[1]);
        long registerB = Long.parseLong(fileContent.get(1).split(": ")[1]);
        long registerC = Long.parseLong(fileContent.get(2).split(": ")[1]);
        for (String num : fileContent.get(4).split(": ")[1].split(",")) program.add(Long.parseLong(num));

        StringJoiner part1Res = new StringJoiner(",");
        for (long val : run(registerA, registerB, registerC)) part1Res.add(Long.toString(val));
        System.out.println("Part 1 res: " + part1Res);

        // Part 2: the program is a loop that outputs one value and then divides A by
        // 8 (adv 3) until A is 0. So the last output only depends on the highest 3
        // bits of A, the one before it on the next 3 bits, and so on. Build A from
        // the end of the program backwards, 3 bits at a time, keeping every value
        // whose output matches the tail of the program seen so far.
        List<Long> candidates = new ArrayList<>(List.of(0L));
        for (int i = program.size() - 1; i >= 0; i--) {
            List<Long> tail = program.subList(i, program.size());
            List<Long> nextCandidates = new ArrayList<>();
            for (long candidate : candidates) {
                for (long bits = 0; bits < 8; bits++) {
                    if (run(candidate * 8 + bits, registerB, registerC).equals(tail)) nextCandidates.add(candidate * 8 + bits);
                }
            }
            candidates = nextCandidates;
        }

        long part2Res = 0;
        for (long a : candidates) {
            if (a > 0 && (part2Res == 0 || a < part2Res)) part2Res = a;
        }
        if (part2Res > 0) {
            System.out.println("Part 2 res: " + part2Res);
        } else {
            System.out.println("Part 2: no value of A makes this program output itself");
        }
    }
}

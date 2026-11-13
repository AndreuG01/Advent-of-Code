import java.nio.file.*;
import java.util.*;

public class Day23 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static List<String[]> program = new ArrayList<>();
    static int mulCount = 0;

    static long valueOf(Map<String, Long> registers, String operand) {
        if (Character.isLetter(operand.charAt(0))) return registers.getOrDefault(operand, 0L);
        return Long.parseLong(operand);
    }

    static Map<String, Long> run(long a, int stop) {
        Map<String, Long> registers = new HashMap<>();
        registers.put("a", a);
        int position = 0;
        mulCount = 0;
        while (position >= 0 && position < program.size() && position != stop) {
            String[] instruction = program.get(position);
            String name = instruction[0], x = instruction[1];
            long y = valueOf(registers, instruction[2]);
            if (name.equals("set")) {
                registers.put(x, y);
            } else if (name.equals("sub")) {
                registers.put(x, registers.getOrDefault(x, 0L) - y);
            } else if (name.equals("mul")) {
                registers.put(x, registers.getOrDefault(x, 0L) * y);
                mulCount++;
            } else if (valueOf(registers, x) != 0) {
                position += y;
                continue;
            }
            position++;
        }
        return registers;
    }

    static boolean isPrime(long number) {
        for (long divisor = 2; divisor * divisor <= number; divisor++) {
            if (number % divisor == 0) return false;
        }
        return true;
    }

    public static void main(String[] args) throws Exception {
        for (String line : readLines(args[0])) program.add(line.split(" "));

        run(0, -1);
        int part1Res = mulCount;
        int part2Res = 0;

        // Part 2: the first 8 instructions set b and c. The rest is two slow nested loops
        // that set f to 0 when b is not prime, then add 1 to h and move b forward until it
        // reaches c. So h ends as the count of non primes from b to c, in jumps of the
        // value in the instruction before the last ("sub b -17").
        Map<String, Long> registers = run(1, 8);
        long jump = -Long.parseLong(program.get(program.size() - 2)[2]);
        for (long number = registers.get("b"); number <= registers.get("c"); number += jump) {
            if (!isPrime(number)) part2Res++;
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day19 {
    static String inputPath;

    static String readText() throws Exception {
        return Files.readString(Path.of(inputPath)).stripTrailing();
    }

    static List<String> readLines() throws Exception {
        return readText().lines().toList();
    }

    // Every integer in a line, with its sign when it has one
    static long[] numbersIn(String line) {
        List<Long> numbers = new ArrayList<>();
        int i = 0;
        while (i < line.length()) {
            boolean negative = line.charAt(i) == '-' && i + 1 < line.length() && Character.isDigit(line.charAt(i + 1));
            if (Character.isDigit(line.charAt(i)) || negative) {
                int end = i + (negative ? 1 : 0);
                long value = 0;
                while (end < line.length() && Character.isDigit(line.charAt(end))) {
                    value = value * 10 + line.charAt(end) - '0';
                    end++;
                }
                numbers.add(negative ? -value : value);
                i = end;
            } else {
                i++;
            }
        }
        return numbers.stream().mapToLong(Long::longValue).toArray();
    }

    static long operate(String name, long[] r, long a, long b) {
        int ra = (int) a, rb = (int) b;
        switch (name) {
            case "addr": return r[ra] + r[rb];
            case "addi": return r[ra] + b;
            case "mulr": return r[ra] * r[rb];
            case "muli": return r[ra] * b;
            case "banr": return r[ra] & r[rb];
            case "bani": return r[ra] & b;
            case "borr": return r[ra] | r[rb];
            case "bori": return r[ra] | b;
            case "setr": return r[ra];
            case "seti": return a;
            case "gtir": return a > r[rb] ? 1 : 0;
            case "gtri": return r[ra] > b ? 1 : 0;
            case "gtrr": return r[ra] > r[rb] ? 1 : 0;
            case "eqir": return a == r[rb] ? 1 : 0;
            case "eqri": return r[ra] == b ? 1 : 0;
            default: return r[ra] == r[rb] ? 1 : 0;  // eqrr
        }
    }

    record Instruction(String name, long a, long b, long c) {}

    static int ipRegister;
    static List<Instruction> program = new ArrayList<>();

    static long sumOfDivisors(long number) {
        long total = 0;
        for (long i = 1; i <= number; i++) {
            if (number % i == 0) total += i;
        }
        return total;
    }

    static long run(long firstRegister) {
        long[] registers = {firstRegister, 0, 0, 0, 0, 0};
        long ip = 0;
        long steps = 0;
        while (0 <= ip && ip < program.size()) {
            // The program jumps to the end to prepare a number, comes back to
            // instruction 1 and then adds up the divisors of that number with two
            // nested loops: far too slow to run, so do it directly
            if (ip == 1 && steps > 1) return sumOfDivisors(Arrays.stream(registers).max().getAsLong());

            registers[ipRegister] = ip;
            Instruction instruction = program.get((int) ip);
            registers[(int) instruction.c()] = operate(instruction.name(), registers, instruction.a(), instruction.b());
            ip = registers[ipRegister] + 1;
            steps++;
        }
        return registers[0];
    }

    public static void main(String[] args) throws Exception {
        inputPath = args[0];
        List<String> lines = readLines();
        ipRegister = (int) numbersIn(lines.get(0))[0];
        for (String line : lines.subList(1, lines.size())) {
            long[] numbers = numbersIn(line);
            program.add(new Instruction(line.substring(0, 4), numbers[0], numbers[1], numbers[2]));
        }

        System.out.println("Part 1 res: " + run(0));
        System.out.println("Part 2 res: " + run(1));
    }
}

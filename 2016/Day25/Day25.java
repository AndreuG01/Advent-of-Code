import java.nio.file.*;
import java.util.*;

public class Day25 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static boolean isRegister(String operand) {
        return operand.length() == 1 && operand.charAt(0) >= 'a' && operand.charAt(0) <= 'd';
    }

    static int register(String operand) {
        return operand.charAt(0) - 'a';
    }

    static long value(long[] registers, String operand) {
        return isRegister(operand) ? registers[register(operand)] : Long.parseLong(operand);
    }

    static boolean isAddLoop(List<String[]> program, int i) {
        // "inc x, dec y, jnz y -2" adds y to x one by one
        if (i + 2 >= program.size()) return false;
        String[] first = program.get(i), second = program.get(i + 1), third = program.get(i + 2);
        return first[0].equals("inc") && second[0].equals("dec") && third[0].equals("jnz")
            && third[1].equals(second[1]) && third[2].equals("-2");
    }

    static boolean isClock(List<String[]> program, long a) {
        long[] registers = {a, 0, 0, 0};
        int expected = 0;
        Set<List<Long>> seen = new HashSet<>();  // program states right after each output
        int i = 0;
        while (i < program.size()) {
            if (isAddLoop(program, i)) {
                int target = register(program.get(i)[1]);
                int counter = register(program.get(i + 1)[1]);
                registers[target] += registers[counter];
                registers[counter] = 0;
                i += 3;
                continue;
            }

            String[] instruction = program.get(i);
            switch (instruction[0]) {
                case "cpy" -> registers[register(instruction[2])] = value(registers, instruction[1]);
                case "inc" -> registers[register(instruction[1])] += 1;
                case "dec" -> registers[register(instruction[1])] -= 1;
                case "jnz" -> {
                    if (value(registers, instruction[1]) != 0) {
                        i += (int) value(registers, instruction[2]);
                        continue;
                    }
                }
                default -> {  // out
                    if (value(registers, instruction[1]) != expected) return false;
                    expected = 1 - expected;
                    // Back in a state already seen: the signal repeats forever
                    List<Long> state = List.of((long) i, (long) expected, registers[0], registers[1], registers[2], registers[3]);
                    if (!seen.add(state)) return true;
                }
            }
            i += 1;
        }
        return false;
    }

    public static void main(String[] args) throws Exception {
        List<String[]> program = new ArrayList<>();
        for (String line : readLines(args[0])) program.add(line.split(" "));

        long a = 1;
        while (!isClock(program, a)) a += 1;

        System.out.println("Part 1 res: " + a);
        System.out.println("Part 2 res: Merry Christmas!");
    }
}

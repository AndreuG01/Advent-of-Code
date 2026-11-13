import java.nio.file.*;
import java.util.*;

public class Day23 {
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

    static boolean isMultiplyLoop(List<String[]> program, int i) {
        // "cpy b c, inc a, dec c, jnz c -2, dec d, jnz d -5" adds b to a, d times
        if (i + 5 >= program.size()) return false;
        String[] names = {"cpy", "inc", "dec", "jnz", "dec", "jnz"};
        for (int j = 0; j < 6; j++) {
            if (!program.get(i + j)[0].equals(names[j])) return false;
        }
        return program.get(i)[2].equals(program.get(i + 2)[1]) && program.get(i + 2)[1].equals(program.get(i + 3)[1])
            && program.get(i + 3)[2].equals("-2") && program.get(i + 4)[1].equals(program.get(i + 5)[1])
            && program.get(i + 5)[2].equals("-5");
    }

    static String[] toggle(String[] instruction) {
        if (instruction.length == 2) {
            return new String[] {instruction[0].equals("inc") ? "dec" : "inc", instruction[1]};
        }
        return new String[] {instruction[0].equals("jnz") ? "cpy" : "jnz", instruction[1], instruction[2]};
    }

    static long run(List<String> fileContent, long a) {
        List<String[]> program = new ArrayList<>();  // tgl changes it
        for (String line : fileContent) program.add(line.split(" "));

        long[] registers = {a, 0, 0, 0};
        int i = 0;
        while (i < program.size()) {
            if (isMultiplyLoop(program, i)) {
                int target = register(program.get(i + 1)[1]);
                int inner = register(program.get(i)[2]);
                int outer = register(program.get(i + 4)[1]);
                registers[target] += value(registers, program.get(i)[1]) * registers[outer];
                registers[inner] = 0;
                registers[outer] = 0;
                i += 6;
                continue;
            }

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
                case "cpy" -> {
                    if (isRegister(instruction[2])) {  // a toggled instruction can be invalid
                        registers[register(instruction[2])] = value(registers, instruction[1]);
                    }
                }
                case "inc" -> registers[register(instruction[1])] += 1;
                case "dec" -> registers[register(instruction[1])] -= 1;
                case "jnz" -> {
                    if (value(registers, instruction[1]) != 0) {
                        i += (int) value(registers, instruction[2]);
                        continue;
                    }
                }
                default -> {  // tgl
                    long target = i + value(registers, instruction[1]);
                    if (target >= 0 && target < program.size()) {
                        program.set((int) target, toggle(program.get((int) target)));
                    }
                }
            }
            i += 1;
        }
        return registers[0];
    }

    public static void main(String[] args) throws Exception {
        List<String> fileContent = readLines(args[0]);

        System.out.println("Part 1 res: " + run(fileContent, 7));
        System.out.println("Part 2 res: " + run(fileContent, 12));
    }
}

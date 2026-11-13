import java.nio.file.*;
import java.util.*;

public class Day18 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static class Program {
        Map<String, Long> registers = new HashMap<>();
        int position = 0;
        Deque<Long> queue = new ArrayDeque<>();
        int sent = 0;

        Program(long programId) {
            registers.put("p", programId);
        }
    }

    static List<String[]> program = new ArrayList<>();

    static long valueOf(Map<String, Long> registers, String operand) {
        if (Character.isLetter(operand.charAt(0))) return registers.getOrDefault(operand, 0L);
        return Long.parseLong(operand);
    }

    // set, add, mul and mod work the same in both parts
    static void arithmetic(Map<String, Long> registers, String name, String x, long y) {
        long value = registers.getOrDefault(x, 0L);
        switch (name) {
            case "set" -> registers.put(x, y);
            case "add" -> registers.put(x, value + y);
            case "mul" -> registers.put(x, value * y);
            default -> registers.put(x, Math.floorMod(value, y));
        }
    }

    static long recoverFrequency() {
        Map<String, Long> registers = new HashMap<>();
        int position = 0;
        long lastSound = 0;
        while (position >= 0 && position < program.size()) {
            String[] instruction = program.get(position);
            String name = instruction[0], x = instruction[1];
            long y = instruction.length > 2 ? valueOf(registers, instruction[2]) : 0;
            if (name.equals("snd")) {
                lastSound = valueOf(registers, x);
            } else if (name.equals("rcv")) {
                if (valueOf(registers, x) != 0) return lastSound;
            } else if (name.equals("jgz")) {
                if (valueOf(registers, x) > 0) {
                    position += y;
                    continue;
                }
            } else {
                arithmetic(registers, name, x, y);
            }
            position++;
        }
        return lastSound;
    }

    static int runUntilBlocked(Program me, Program other) {
        int executed = 0;
        while (me.position >= 0 && me.position < program.size()) {
            String[] instruction = program.get(me.position);
            String name = instruction[0], x = instruction[1];
            long y = instruction.length > 2 ? valueOf(me.registers, instruction[2]) : 0;
            if (name.equals("snd")) {
                other.queue.addLast(valueOf(me.registers, x));
                me.sent++;
            } else if (name.equals("rcv")) {
                if (me.queue.isEmpty()) return executed;  // wait for the other program
                me.registers.put(x, me.queue.pollFirst());
            } else if (name.equals("jgz")) {
                if (valueOf(me.registers, x) > 0) {
                    me.position += y;
                    executed++;
                    continue;
                }
            } else {
                arithmetic(me.registers, name, x, y);
            }
            me.position++;
            executed++;
        }
        return executed;
    }

    public static void main(String[] args) throws Exception {
        for (String line : readLines(args[0])) program.add(line.split(" "));

        long part1Res = recoverFrequency();

        // Take turns until neither program can move: that is the deadlock
        Program program0 = new Program(0);
        Program program1 = new Program(1);
        while (runUntilBlocked(program0, program1) + runUntilBlocked(program1, program0) > 0) {
        }
        int part2Res = program1.sent;

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day8 {
    record Result(int acc, boolean finished) {}

    // Returns the accumulator and whether the program reached its end
    static Result run(String[] operations, int[] arguments) {
        int acc = 0;
        int pos = 0;
        Set<Integer> visited = new HashSet<>();
        while (pos < operations.length && !visited.contains(pos)) {
            visited.add(pos);
            if (operations[pos].equals("acc")) acc += arguments[pos];
            pos += operations[pos].equals("jmp") ? arguments[pos] : 1;
        }
        return new Result(acc, pos >= operations.length);
    }

    public static void main(String[] args) throws Exception {
        String[] lines = Files.readString(Path.of(args[0])).strip().split("\n");
        String[] operations = new String[lines.length];
        int[] arguments = new int[lines.length];
        for (int i = 0; i < lines.length; i++) {
            String[] parts = lines[i].split(" ");
            operations[i] = parts[0];
            arguments[i] = Integer.parseInt(parts[1]);
        }

        int part1Res = run(operations, arguments).acc();
        int part2Res = 0;

        // Part 2: try swapping each jmp and nop until the program ends
        for (int i = 0; i < operations.length; i++) {
            if (operations[i].equals("acc")) continue;
            String[] fixed = operations.clone();
            fixed[i] = operations[i].equals("jmp") ? "nop" : "jmp";
            Result result = run(fixed, arguments);
            if (result.finished()) {
                part2Res = result.acc();
                break;
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

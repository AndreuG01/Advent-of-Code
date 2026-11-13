import java.nio.file.*;
import java.util.*;

public class Day2 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static int[] program;

    static int run(int[] start) {
        int[] memory = start.clone();
        int ip = 0;
        while (memory[ip] != 99) {
            int a = memory[ip + 1], b = memory[ip + 2], target = memory[ip + 3];
            memory[target] = memory[ip] == 1 ? memory[a] + memory[b] : memory[a] * memory[b];
            ip += 4;
        }
        return memory[0];
    }

    static int runWith(int noun, int verb) {
        int[] memory = program.clone();
        memory[1] = noun;
        memory[2] = verb;
        return run(memory);
    }

    public static void main(String[] args) throws Exception {
        program = Arrays.stream(readText(args[0]).split(",")).mapToInt(Integer::parseInt).toArray();

        int part1Res = 0;
        int part2Res = 0;

        // The example is too short for the noun and verb of the puzzle: it runs as it is
        if (program.length <= 12) {
            part1Res = run(program);
        } else {
            part1Res = runWith(12, 2);
            for (int noun = 0; noun < 100; noun++) {
                for (int verb = 0; verb < 100; verb++) {
                    if (runWith(noun, verb) == 19690720) part2Res = 100 * noun + verb;
                }
            }
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.util.*;

public class Day13 {
    public static void main(String[] args) throws Exception {
        String[] lines = Files.readString(Path.of(args[0])).strip().split("\n");
        long earliest = Long.parseLong(lines[0]);

        // (position in the list, bus ID), ignoring the buses out of service
        List<long[]> buses = new ArrayList<>();
        String[] schedule = lines[1].split(",");
        for (int i = 0; i < schedule.length; i++) {
            if (!schedule[i].equals("x")) buses.add(new long[]{i, Long.parseLong(schedule[i])});
        }

        long part1Res = 0;
        long part2Res = 0;

        long bestWait = -1;
        for (long[] bus : buses) {
            long wait = (bus[1] - earliest % bus[1]) % bus[1];
            if (bestWait == -1 || wait < bestWait) {
                bestWait = wait;
                part1Res = bus[1] * wait;
            }
        }

        // Part 2: once a timestamp works for some buses, it works again every lcm of them
        // (the IDs are prime, so their product), so each new bus is found jumping by that step
        long step = 1;
        for (long[] bus : buses) {
            while ((part2Res + bus[0]) % bus[1] != 0) part2Res += step;
            step *= bus[1];
        }

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

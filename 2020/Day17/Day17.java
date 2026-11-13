import java.nio.file.*;
import java.util.*;

public class Day17 {
    // Each cube is stored as one number, with a coordinate every 6 bits,
    // so moving to a neighbour is just adding a number. The cubes never go
    // further than 6 from the input, so the coordinates fit
    static final int BASE = 64;
    static final int CENTRE = 16;
    static String[] lines;

    static int boot(int dimensions) {
        // Only the active cubes are stored, because the grid is infinite
        int zWCentre = 0;
        int weight = BASE * BASE;
        for (int i = 2; i < dimensions; i++) {
            zWCentre += CENTRE * weight;
            weight *= BASE;
        }
        Set<Integer> active = new HashSet<>();
        for (int y = 0; y < lines.length; y++) {
            for (int x = 0; x < lines[y].length(); x++) {
                if (lines[y].charAt(x) == '#') active.add(x + CENTRE + (y + CENTRE) * BASE + zWCentre);
            }
        }

        List<Integer> offsets = new ArrayList<>(List.of(0));
        weight = 1;
        for (int i = 0; i < dimensions; i++) {
            List<Integer> newOffsets = new ArrayList<>();
            for (int offset : offsets) {
                for (int step = -1; step <= 1; step++) newOffsets.add(offset + step * weight);
            }
            offsets = newOffsets;
            weight *= BASE;
        }
        offsets.removeIf(offset -> offset == 0);

        for (int cycle = 0; cycle < 6; cycle++) {
            // Every active cube adds 1 to all its neighbours
            Map<Integer, Integer> counts = new HashMap<>();
            for (int cube : active) {
                for (int offset : offsets) counts.merge(cube + offset, 1, Integer::sum);
            }
            Set<Integer> newActive = new HashSet<>();
            for (var entry : counts.entrySet()) {
                int count = entry.getValue();
                if (count == 3 || (count == 2 && active.contains(entry.getKey()))) newActive.add(entry.getKey());
            }
            active = newActive;
        }

        return active.size();
    }

    public static void main(String[] args) throws Exception {
        lines = Files.readString(Path.of(args[0])).strip().split("\n");

        System.out.println("Part 1 res: " + boot(3));
        System.out.println("Part 2 res: " + boot(4));
    }
}

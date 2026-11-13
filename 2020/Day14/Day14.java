import java.nio.file.*;
import java.util.*;

public class Day14 {
    static long maskValue(String mask, String xBecomes) {
        return Long.parseLong(mask.replace("X", xBecomes), 2);
    }

    static List<Long> floatingAddresses(long address, String mask) {
        // The 1s of the mask set bits and each X doubles the addresses
        List<Long> addresses = new ArrayList<>(List.of(address | maskValue(mask, "0")));
        for (int i = 0; i < mask.length(); i++) {
            if (mask.charAt(i) != 'X') continue;
            long bit = 1L << (mask.length() - 1 - i);
            List<Long> newAddresses = new ArrayList<>();
            for (long value : addresses) {
                newAddresses.add(value & ~bit);
                newAddresses.add(value | bit);
            }
            addresses = newAddresses;
        }
        return addresses;
    }

    static long total(Map<Long, Long> memory) {
        return memory.values().stream().mapToLong(Long::longValue).sum();
    }

    public static void main(String[] args) throws Exception {
        Map<Long, Long> memory = new HashMap<>();
        Map<Long, Long> memory2 = new HashMap<>();
        String mask = "";

        for (String line : Files.readString(Path.of(args[0])).strip().split("\n")) {
            String[] parts = line.split(" = ");
            if (parts[0].equals("mask")) {
                mask = parts[1];
                continue;
            }
            long address = Long.parseLong(parts[0].substring(4, parts[0].length() - 1));
            long value = Long.parseLong(parts[1]);
            // The 1s of the mask set bits, the 0s clear them
            memory.put(address, (value | maskValue(mask, "0")) & maskValue(mask, "1"));
            // Part 2: the mask now changes where the values go
            for (long floating : floatingAddresses(address, mask)) memory2.put(floating, value);
        }

        System.out.println("Part 1 res: " + total(memory));
        System.out.println("Part 2 res: " + total(memory2));
    }
}

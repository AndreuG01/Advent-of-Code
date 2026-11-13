import java.math.BigInteger;
import java.nio.file.*;
import java.util.*;

public class Day22 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static List<String> fileContent;

    static BigInteger[] shuffle(BigInteger size) {
        // A shuffle moves the card at position p to (a * p + b) % size
        BigInteger a = BigInteger.ONE, b = BigInteger.ZERO;
        for (String line : fileContent) {
            if (line.equals("deal into new stack")) {
                a = a.negate();
                b = b.negate().subtract(BigInteger.ONE);
            } else {
                BigInteger value = new BigInteger(line.substring(line.lastIndexOf(' ') + 1));
                if (line.startsWith("cut")) {
                    b = b.subtract(value);
                } else {
                    a = a.multiply(value);
                    b = b.multiply(value);
                }
            }
        }
        return new BigInteger[] {a.mod(size), b.mod(size)};
    }

    static BigInteger[] repeat(BigInteger a, BigInteger b, long times, BigInteger size) {
        // Same as modular exponentiation: applying the shuffle to itself doubles it
        BigInteger resultA = BigInteger.ONE, resultB = BigInteger.ZERO;
        while (times > 0) {
            if (times % 2 == 1) {
                resultA = resultA.multiply(a).mod(size);
                resultB = resultB.multiply(a).add(b).mod(size);
            }
            b = a.multiply(b).add(b).mod(size);
            a = a.multiply(a).mod(size);
            times /= 2;
        }
        return new BigInteger[] {resultA, resultB};
    }

    public static void main(String[] args) throws Exception {
        fileContent = readLines(args[0]);

        BigInteger size = BigInteger.valueOf(10007);
        BigInteger[] once = shuffle(size);
        BigInteger part1Res = once[0].multiply(BigInteger.valueOf(2019)).add(once[1]).mod(size);

        // Which card ends at position 2020: undo a * p + b
        size = BigInteger.valueOf(119315717514047L);
        once = shuffle(size);
        BigInteger[] all = repeat(once[0], once[1], 101741582076661L, size);
        BigInteger part2Res = BigInteger.valueOf(2020).subtract(all[1]).multiply(all[0].modInverse(size)).mod(size);

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

import java.nio.file.*;
import java.security.MessageDigest;
import java.util.*;

public class Day14 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static final byte[] HEX = "0123456789abcdef".getBytes();

    static byte[] hexMd5(MessageDigest md5, byte[] message) {
        byte[] digest = md5.digest(message);
        byte[] res = new byte[32];
        for (int i = 0; i < 16; i++) {
            res[2 * i] = HEX[(digest[i] & 0xff) >> 4];
            res[2 * i + 1] = HEX[digest[i] & 15];
        }
        return res;
    }

    static boolean hasFive(byte[] hash, byte letter) {
        int run = 0;
        for (byte c : hash) {
            run = c == letter ? run + 1 : 0;
            if (run == 5) return true;
        }
        return false;
    }

    static int find64thKey(String salt, int stretch) throws Exception {
        MessageDigest md5 = MessageDigest.getInstance("MD5");
        List<byte[]> hashes = new ArrayList<>();  // each hash is needed by the next 1000 indices, so keep them

        int keys = 0;
        int index = 0;
        while (true) {
            while (hashes.size() <= index + 1000) {
                byte[] digest = hexMd5(md5, (salt + hashes.size()).getBytes());
                for (int i = 0; i < stretch; i++) digest = hexMd5(md5, digest);
                hashes.add(digest);
            }

            byte[] current = hashes.get(index);
            for (int i = 0; i + 2 < current.length; i++) {
                if (current[i] == current[i + 1] && current[i] == current[i + 2]) {
                    for (int other = index + 1; other <= index + 1000; other++) {
                        if (hasFive(hashes.get(other), current[i])) {
                            keys += 1;
                            if (keys == 64) return index;
                            break;
                        }
                    }
                    break;  // only the first triplet counts
                }
            }
            index += 1;
        }
    }

    public static void main(String[] args) throws Exception {
        String fileContent = readText(args[0]);

        System.out.println("Part 1 res: " + find64thKey(fileContent, 0));
        System.out.println("Part 2 res: " + find64thKey(fileContent, 2016));
    }
}

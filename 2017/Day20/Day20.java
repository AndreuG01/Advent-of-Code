import java.nio.file.*;
import java.util.*;

public class Day20 {
    static String readText(String path) throws Exception {
        return Files.readString(Path.of(path)).strip();
    }

    static List<String> readLines(String path) throws Exception {
        return readText(path).lines().toList();
    }

    static class Particle {
        long[] position, velocity, acceleration;

        Particle(long[] values) {
            position = Arrays.copyOfRange(values, 0, 3);
            velocity = Arrays.copyOfRange(values, 3, 6);
            acceleration = Arrays.copyOfRange(values, 6, 9);
        }
    }

    // After t ticks a position is p + v * t + a * t * (t + 1) / 2, so jump far ahead
    // and compare distances. Comparing |a| alone is not enough: particles can tie.
    static long distanceAfter(Particle particle, long ticks) {
        long total = 0;
        for (int i = 0; i < 3; i++) {
            total += Math.abs(particle.position[i] + particle.velocity[i] * ticks
                + particle.acceleration[i] * ticks * (ticks + 1) / 2);
        }
        return total;
    }

    public static void main(String[] args) throws Exception {
        List<Particle> particles = new ArrayList<>();
        for (String line : readLines(args[0])) {
            // e.g. "p=< 3,0,0>, v=< 2,0,0>, a=<-1,0,0>"
            long[] values = Arrays.stream(line.replaceAll("[^-0-9]+", " ").trim().split(" "))
                .mapToLong(Long::parseLong).toArray();
            particles.add(new Particle(values));
        }

        int part1Res = 0;
        for (int i = 1; i < particles.size(); i++) {
            if (distanceAfter(particles.get(i), 1000000) < distanceAfter(particles.get(part1Res), 1000000)) {
                part1Res = i;
            }
        }

        // Part 2: tick until collisions are long over
        List<Particle> alive = new ArrayList<>(particles);
        for (int tick = 0; tick < 1000; tick++) {
            Map<String, Integer> places = new HashMap<>();
            for (Particle particle : alive) {
                for (int i = 0; i < 3; i++) {
                    particle.velocity[i] += particle.acceleration[i];
                    particle.position[i] += particle.velocity[i];
                }
                places.merge(Arrays.toString(particle.position), 1, Integer::sum);
            }
            alive.removeIf(particle -> places.get(Arrays.toString(particle.position)) > 1);
        }
        int part2Res = alive.size();

        System.out.println("Part 1 res: " + part1Res);
        System.out.println("Part 2 res: " + part2Res);
    }
}

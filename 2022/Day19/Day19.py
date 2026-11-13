import sys
import re

file_content = open(sys.argv[1]).read()

# Every blueprint has 7 numbers, whatever the line breaks are
nums = [int(num) for num in re.findall(r"[0-9]+", file_content)]
blueprints = [nums[i:i + 7] for i in range(0, len(nums), 7)]


def ceil_div(a: int, b: int) -> int:
    return 0 if a <= 0 else (a + b - 1) // b


def most_geodes(blueprint, total_time: int) -> int:
    _, ore_ore, clay_ore, obsidian_ore, obsidian_clay, geode_ore, geode_obsidian = blueprint
    max_ore = max(ore_ore, clay_ore, obsidian_ore, geode_ore)
    best = 0

    # Instead of going minute by minute, decide which robot to build next and jump to when it is ready.
    # A geode robot is counted as all the geodes it will open, so geodes need no other state.
    def search(time, ore, clay, obsidian, ore_robots, clay_robots, obsidian_robots, geodes):
        nonlocal best
        best = max(best, geodes)
        # Even building a geode robot every minute from now on would not be enough
        if geodes + time * (time - 1) // 2 <= best: return

        if obsidian_robots > 0:
            wait = max(ceil_div(geode_ore - ore, ore_robots), ceil_div(geode_obsidian - obsidian, obsidian_robots)) + 1
            if wait < time:
                search(time - wait, ore + ore_robots * wait - geode_ore, clay + clay_robots * wait,
                       obsidian + obsidian_robots * wait - geode_obsidian, ore_robots, clay_robots, obsidian_robots, geodes + time - wait)
        if clay_robots > 0 and obsidian_robots < geode_obsidian:
            wait = max(ceil_div(obsidian_ore - ore, ore_robots), ceil_div(obsidian_clay - clay, clay_robots)) + 1
            if wait < time:
                search(time - wait, ore + ore_robots * wait - obsidian_ore, clay + clay_robots * wait - obsidian_clay,
                       obsidian + obsidian_robots * wait, ore_robots, clay_robots, obsidian_robots + 1, geodes)
        # No need for more robots of a type than what can be spent in a minute
        if clay_robots < obsidian_clay:
            wait = ceil_div(clay_ore - ore, ore_robots) + 1
            if wait < time:
                search(time - wait, ore + ore_robots * wait - clay_ore, clay + clay_robots * wait,
                       obsidian + obsidian_robots * wait, ore_robots, clay_robots + 1, obsidian_robots, geodes)
        if ore_robots < max_ore:
            wait = ceil_div(ore_ore - ore, ore_robots) + 1
            if wait < time:
                search(time - wait, ore + ore_robots * wait - ore_ore, clay + clay_robots * wait,
                       obsidian + obsidian_robots * wait, ore_robots + 1, clay_robots, obsidian_robots, geodes)

    search(total_time, 0, 0, 0, 1, 0, 0, 0)
    return best


part_1_res = sum([blueprint[0] * most_geodes(blueprint, 24) for blueprint in blueprints])

part_2_res = 1
for blueprint in blueprints[:3]:
    part_2_res *= most_geodes(blueprint, 32)


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")

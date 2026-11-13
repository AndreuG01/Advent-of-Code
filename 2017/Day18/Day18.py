import sys
from collections import defaultdict, deque

file_content = open(sys.argv[1]).read().strip()

part_1_res = 0
part_2_res = 0

program = [line.split() for line in file_content.splitlines()]


def value_of(registers: dict, operand: str) -> int:
    return registers[operand] if operand.isalpha() else int(operand)


def recover_frequency() -> int:
    registers = defaultdict(int)
    position = 0
    last_sound = 0
    while 0 <= position < len(program):
        instruction = program[position]
        name, x = instruction[0], instruction[1]
        y = value_of(registers, instruction[2]) if len(instruction) > 2 else 0
        if name == "snd":
            last_sound = value_of(registers, x)
        elif name == "set":
            registers[x] = y
        elif name == "add":
            registers[x] += y
        elif name == "mul":
            registers[x] *= y
        elif name == "mod":
            registers[x] %= y
        elif name == "rcv":
            if value_of(registers, x) != 0:
                return last_sound
        elif name == "jgz":
            if value_of(registers, x) > 0:
                position += y
                continue
        position += 1
    return last_sound


def run_until_blocked(me: dict, other: dict) -> int:
    executed = 0
    registers = me["registers"]
    while 0 <= me["position"] < len(program):
        instruction = program[me["position"]]
        name, x = instruction[0], instruction[1]
        y = value_of(registers, instruction[2]) if len(instruction) > 2 else 0
        if name == "snd":
            other["queue"].append(value_of(registers, x))
            me["sent"] += 1
        elif name == "set":
            registers[x] = y
        elif name == "add":
            registers[x] += y
        elif name == "mul":
            registers[x] *= y
        elif name == "mod":
            registers[x] %= y
        elif name == "rcv":
            if not me["queue"]:
                return executed  # wait for the other program
            registers[x] = me["queue"].popleft()
        elif name == "jgz":
            if value_of(registers, x) > 0:
                me["position"] += y
                executed += 1
                continue
        me["position"] += 1
        executed += 1
    return executed


def new_program(program_id: int) -> dict:
    registers = defaultdict(int)
    registers["p"] = program_id
    return {"registers": registers, "position": 0, "queue": deque(), "sent": 0}


part_1_res = recover_frequency()

# Take turns until neither program can move: that is the deadlock
program_0 = new_program(0)
program_1 = new_program(1)
while run_until_blocked(program_0, program_1) + run_until_blocked(program_1, program_0) > 0:
    pass
part_2_res = program_1["sent"]


print(f"Part 1 res: {part_1_res}")
print(f"Part 2 res: {part_2_res}")

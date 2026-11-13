#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Instruction {
    string operation;
    int argument;
};

// Returns the accumulator and whether the program reached its end
pair<int, bool> run(const vector<Instruction>& program) {
    int acc = 0;
    int pos = 0;
    set<int> visited;
    while (pos < (int)program.size() && !visited.count(pos)) {
        visited.insert(pos);
        const Instruction& instruction = program[pos];
        if (instruction.operation == "acc") acc += instruction.argument;
        pos += instruction.operation == "jmp" ? instruction.argument : 1;
    }
    return {acc, pos >= (int)program.size()};
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    vector<Instruction> program;
    string operation;
    int argument;
    while (file >> operation >> argument) program.push_back({operation, argument});

    int part_1_res = run(program).first;
    int part_2_res = 0;

    // Part 2: try swapping each jmp and nop until the program ends
    for (size_t i = 0; i < program.size(); i++) {
        if (program[i].operation == "acc") continue;
        vector<Instruction> fixed = program;
        fixed[i].operation = program[i].operation == "jmp" ? "nop" : "jmp";
        auto [acc, finished] = run(fixed);
        if (finished) {
            part_2_res = acc;
            break;
        }
    }

    cout << "Part 1 res: " << part_1_res << endl;
    cout << "Part 2 res: " << part_2_res << endl;
}

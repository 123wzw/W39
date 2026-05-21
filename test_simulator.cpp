#include <iostream>
#include <iomanip>
#include <cstring>
#include <vector>
#include "cpu.h"
#include "instructions.h"

struct TestCase {
    std::string name;
    std::vector<uint32_t> instructions;
    uint32_t expected_reg;
    int reg_idx;
    int max_steps;
};

bool runTest(const TestCase& test) {
    std::cout << "Running test: " << test.name << " ... ";

    CPU cpu;
    cpu.reset();
    cpu.pc = 0x1000;

    uint32_t addr = 0x1000;
    for (uint32_t instr : test.instructions) {
        cpu.writeMem32(addr, instr);
        addr += 4;
    }

    bool halt = false;
    int steps = 0;
    while (!halt && steps < test.max_steps) {
        uint32_t instr = cpu.readMem32(cpu.pc);
        Instruction inst = Instructions::decode(instr);
        Instructions::execute(cpu, inst, halt);
        steps++;
    }

    uint32_t actual = cpu.regs[test.reg_idx];
    if (actual == test.expected_reg) {
        std::cout << "PASS (x" << test.reg_idx << " = 0x"
                  << std::hex << actual << std::dec << ")" << std::endl;
        return true;
    } else {
        std::cout << "FAIL" << std::endl;
        std::cout << "  Expected x" << test.reg_idx << " = 0x"
                  << std::hex << test.expected_reg << std::dec << std::endl;
        std::cout << "  Actual   x" << test.reg_idx << " = 0x"
                  << std::hex << actual << std::dec << std::endl;
        return false;
    }
}

int main() {
    std::vector<TestCase> tests = {
        {
            "ADD immediate",
            {
                0x00A00093,  // addi x1, x0, 10
                0x00508113,  // addi x2, x1, 5
                0x00000073   // ecall
            },
            15, 2, 10
        },
        {
            "ADD/SUB register",
            {
                0x00A00093,  // addi x1, x0, 10
                0x00500113,  // addi x2, x0, 5
                0x002081B3,  // add x3, x1, x2
                0x40208233,  // sub x4, x1, x2
                0x00000073   // ecall
            },
            5, 4, 10
        },
        {
            "Bitwise operations",
            {
                0x0FF00093,  // addi x1, x0, 0xFF
                0x0F000113,  // addi x2, x0, 0xF0
                0x0020F1B3,  // and x3, x1, x2
                0x0020E233,  // or x4, x1, x2
                0x0020C2B3,  // xor x5, x1, x2
                0x00000073   // ecall
            },
            0x0F, 3, 10
        },
        {
            "Shift operations",
            {
                0x00100093,  // addi x1, x0, 1
                0x00309113,  // slli x2, x1, 3
                0x4020D193,  // srai x3, x2, 1
                0x0020D213,  // srli x4, x2, 1
                0x00000073   // ecall
            },
            4, 4, 10
        },
        {
            "Load/Store word",
            {
                0x02000113,  // addi x2, x0, 32
                0xFF010113,  // addi x2, x2, -16
                0x06400093,  // addi x1, x0, 100
                0x00112023,  // sw x1, 0(x2)
                0x00012183,  // lw x3, 0(x2)
                0x00000073   // ecall
            },
            100, 3, 10
        },
        {
            "Branch equal (taken)",
            {
                0x00500093,  // addi x1, x0, 5
                0x00500113,  // addi x2, x0, 5
                0x00208463,  // beq x1, x2, skip (offset = 8)
                0x00100193,  // addi x3, x0, 1 (should be skipped)
                0x00000073,  // ecall (skip)
            },
            0, 3, 10
        },
        {
            "Branch not equal (not taken)",
            {
                0x00500093,  // addi x1, x0, 5
                0x00A00113,  // addi x2, x0, 10
                0x00209463,  // bne x1, x2, skip (offset = 8)
                0x00100193,  // addi x3, x0, 1 (should be skipped)
                0x00000073,  // ecall (skip)
            },
            0, 3, 10
        },
        {
            "Branch less than",
            {
                0x00500093,  // addi x1, x0, 5
                0x00A00113,  // addi x2, x0, 10
                0x0020C463,  // blt x1, x2, skip (offset = 8)
                0x00100193,  // addi x3, x0, 1 (should be skipped)
                0x00000073,  // ecall (skip)
            },
            0, 3, 10
        },
        {
            "Branch backward (loop)",
            {
                0x00000093,  // addi x1, x0, 0
                0x00300113,  // addi x2, x0, 3
                0x00208463,  // beq x1, x2, exit (offset = 8)
                0x00100093,  // addi x1, x1, 1
                0xFF9FF06F,  // jal x0, -8 (loop back)
                0x00000073,  // exit: ecall
            },
            3, 1, 20
        },
        {
            "Set less than",
            {
                0x00A00093,  // addi x1, x0, 10
                0x01400113,  // addi x2, x0, 20
                0x0020A1B3,  // slt x3, x1, x2
                0x0010A233,  // slt x4, x2, x1
                0x00000073   // ecall
            },
            1, 3, 10
        },
        {
            "LUI and AUIPC",
            {
                0x000100B7,  // lui x1, 0x10
                0x00010117,  // auipc x2, 0x10
                0x00000073   // ecall
            },
            0x00010000, 1, 10
        },
        {
            "JAL and JALR",
            {
                0x008000EF,  // jal x1, target
                0x00000073,  // ecall (skipped)
                0x00100193,  // target: addi x3, x0, 1
                0x000080E7,  // jalr x1, 0(x1)
                0x00000073   // ecall
            },
            1, 3, 10
        },
        {
            "Load byte/half unsigned",
            {
                0x10000113,  // addi x2, x0, 0x1000
                0xAABBCCDD,  // data
                0x00010183,  // lb x3, 0(x2)
                0x00410203,  // lbu x4, 4(x2)
                0x00612283,  // lhu x5, 6(x2)
                0x00000073   // ecall
            },
            0xDD, 4, 20
        },
        {
            "MMIO console output",
            {
                0x48000093,  // addi x1, x0, 72 ('H')
                0x10000113,  // addi x2, x0, 0x10000000 (MMIO addr)
                0x00112023,  // sw x1, 0(x2)
                0x65000093,  // addi x1, x0, 101 ('e')
                0x00112023,  // sw x1, 0(x2)
                0x6C000093,  // addi x1, x0, 108 ('l')
                0x00112023,  // sw x1, 0(x2)
                0x6C000093,  // addi x1, x0, 108 ('l')
                0x00112023,  // sw x1, 0(x2)
                0x6F000093,  // addi x1, x0, 111 ('o')
                0x00112023,  // sw x1, 0(x2)
                0x0A000093,  // addi x1, x0, 10 ('\n')
                0x00112023,  // sw x1, 0(x2)
                0x00000073   // ecall
            },
            10, 1, 30
        }
    };

    int passed = 0;
    int failed = 0;

    std::cout << "RISC-V RV32I Simulator Tests" << std::endl;
    std::cout << "============================" << std::endl << std::endl;

    for (const auto& test : tests) {
        if (runTest(test)) {
            passed++;
        } else {
            failed++;
        }
    }

    std::cout << std::endl << "============================" << std::endl;
    std::cout << "Results: " << passed << " passed, " << failed << " failed" << std::endl;

    return (failed == 0) ? 0 : 1;
}

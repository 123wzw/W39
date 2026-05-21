#include <iostream>
#include <iomanip>
#include <cstdlib>
#include "elf_parser.h"
#include "cpu.h"
#include "instructions.h"

void printUsage(const char* progName) {
    std::cout << "Usage: " << progName << " <elf_file> [max_instructions]" << std::endl;
    std::cout << "  elf_file: Path to RISC-V 32-bit ELF file" << std::endl;
    std::cout << "  max_instructions: Maximum number of instructions to execute (default: 1000000)" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string elfFile = argv[1];
    int maxInstructions = (argc > 2) ? std::atoi(argv[2]) : 1000000;

    ElfParser elf;
    if (!elf.load(elfFile)) {
        std::cerr << "Failed to load ELF file: " << elfFile << std::endl;
        return 1;
    }

    CPU cpu;
    cpu.loadElf(elf);

    std::cout << "RISC-V RV32I Simulator" << std::endl;
    std::cout << "======================" << std::endl;
    std::cout << "Entry point: 0x" << std::setfill('0') << std::setw(8) << std::hex << elf.getEntryPoint() << std::dec << std::endl;
    std::cout << "Loaded segments: " << elf.getSegments().size() << std::endl;
    for (const auto& seg : elf.getSegments()) {
        std::cout << "  Segment: vaddr=0x" << std::hex << seg.vaddr << std::dec
                  << ", size=0x" << std::hex << seg.data.size() << std::dec << std::endl;
    }
    std::cout << "======================" << std::endl << std::endl;

    int instructionCount = 0;
    bool halt = false;

    while (!halt && instructionCount < maxInstructions) {
        uint32_t pc = cpu.pc;
        uint32_t instr = cpu.readMem32(pc);

        Instruction inst = Instructions::decode(instr);
        std::string disasm = Instructions::disassemble(inst);

        std::cout << "[" << std::setw(6) << instructionCount << "] "
                  << "PC=0x" << std::setfill('0') << std::setw(8) << std::hex << pc << std::dec
                  << " | Instr=0x" << std::setfill('0') << std::setw(8) << std::hex << instr << std::dec
                  << " | " << std::left << std::setw(30) << disasm << std::right
                  << std::endl;

        Instructions::execute(cpu, inst, halt);

        cpu.printRegisters();
        std::cout << "--------------------------------------------------" << std::endl;

        instructionCount++;
    }

    std::cout << std::endl << "Simulation complete." << std::endl;
    std::cout << "Instructions executed: " << instructionCount << std::endl;
    if (halt) {
        std::cout << "Reason: HALT (ecall/ebreak)" << std::endl;
    } else {
        std::cout << "Reason: Maximum instruction count reached" << std::endl;
    }

    std::cout << std::endl << "Final state:" << std::endl;
    cpu.printPc();
    cpu.printRegisters();

    return 0;
}

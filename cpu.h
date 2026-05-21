#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include "elf_parser.h"

class CPU {
public:
    static const int NUM_REGS = 32;
    static const uint32_t MEMORY_SIZE = 0x10000000;
    static const uint32_t MMIO_CONSOLE_OUT = 0x10000000;

    uint32_t regs[NUM_REGS];
    uint32_t pc;
    std::vector<uint8_t> memory;

    CPU();
    void reset();
    void loadElf(const ElfParser& elf);
    uint32_t readMem32(uint32_t addr) const;
    void writeMem32(uint32_t addr, uint32_t value);
    uint32_t readMem16(uint32_t addr) const;
    uint32_t readMem8(uint32_t addr) const;
    void writeMem16(uint32_t addr, uint16_t value);
    void writeMem8(uint32_t addr, uint8_t value);
    void printRegisters() const;
    void printPc() const;

private:
    static const std::string regNames[NUM_REGS];
    void handleMMIOWrite(uint32_t addr, uint8_t value);
};

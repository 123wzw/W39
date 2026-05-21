#include "cpu.h"
#include <iostream>
#include <iomanip>
#include <cstring>

const std::string CPU::regNames[NUM_REGS] = {
    "zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2",
    "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5",
    "a6", "a7", "s2", "s3", "s4", "s5", "s6", "s7",
    "s8", "s9", "s10", "s11", "t3", "t4", "t5", "t6"
};

CPU::CPU() : memory(MEMORY_SIZE, 0) {
    reset();
}

void CPU::reset() {
    memset(regs, 0, sizeof(regs));
    pc = 0;
    regs[2] = MEMORY_SIZE - 0x1000;
}

void CPU::loadElf(const ElfParser& elf) {
    for (const auto& seg : elf.getSegments()) {
        if (seg.vaddr + seg.data.size() <= MEMORY_SIZE) {
            memcpy(memory.data() + seg.vaddr, seg.data.data(), seg.data.size());
        }
    }
    pc = elf.getEntryPoint();
}

uint32_t CPU::readMem32(uint32_t addr) const {
    if (addr == MMIO_CONSOLE_OUT) {
        return 0;
    }
    if (addr + 3 < MEMORY_SIZE) {
        return *reinterpret_cast<const uint32_t*>(memory.data() + addr);
    }
    return 0;
}

void CPU::writeMem32(uint32_t addr, uint32_t value) {
    if (addr >= MMIO_CONSOLE_OUT && addr < MMIO_CONSOLE_OUT + 4) {
        handleMMIOWrite(addr, (uint8_t)(value >> ((addr - MMIO_CONSOLE_OUT) * 8)));
        return;
    }
    if (addr + 3 < MEMORY_SIZE) {
        *reinterpret_cast<uint32_t*>(memory.data() + addr) = value;
    }
}

uint32_t CPU::readMem16(uint32_t addr) const {
    if (addr == MMIO_CONSOLE_OUT) {
        return 0;
    }
    if (addr + 1 < MEMORY_SIZE) {
        return *reinterpret_cast<const uint16_t*>(memory.data() + addr);
    }
    return 0;
}

uint32_t CPU::readMem8(uint32_t addr) const {
    if (addr == MMIO_CONSOLE_OUT) {
        return 0;
    }
    if (addr < MEMORY_SIZE) {
        return memory[addr];
    }
    return 0;
}

void CPU::writeMem16(uint32_t addr, uint16_t value) {
    if (addr >= MMIO_CONSOLE_OUT && addr < MMIO_CONSOLE_OUT + 2) {
        handleMMIOWrite(addr, (uint8_t)(value >> ((addr - MMIO_CONSOLE_OUT) * 8)));
        return;
    }
    if (addr + 1 < MEMORY_SIZE) {
        *reinterpret_cast<uint16_t*>(memory.data() + addr) = value;
    }
}

void CPU::writeMem8(uint32_t addr, uint8_t value) {
    if (addr == MMIO_CONSOLE_OUT) {
        handleMMIOWrite(addr, value);
        return;
    }
    if (addr < MEMORY_SIZE) {
        memory[addr] = value;
    }
}

void CPU::handleMMIOWrite(uint32_t addr, uint8_t value) {
    if (addr == MMIO_CONSOLE_OUT) {
        std::cout << static_cast<char>(value);
        std::cout.flush();
    }
}

void CPU::printRegisters() const {
    std::cout << "Registers:" << std::endl;
    for (int i = 0; i < NUM_REGS; i += 4) {
        for (int j = 0; j < 4 && i + j < NUM_REGS; ++j) {
            int reg_idx = i + j;
            std::cout << std::setw(5) << regNames[reg_idx] << " ("
                      << std::setw(2) << reg_idx << "): 0x"
                      << std::setfill('0') << std::setw(8) << std::hex << regs[reg_idx]
                      << std::dec << std::setfill(' ') << "  ";
        }
        std::cout << std::endl;
    }
}

void CPU::printPc() const {
    std::cout << "PC: 0x" << std::setfill('0') << std::setw(8) << std::hex << pc << std::dec << std::setfill(' ') << std::endl;
}

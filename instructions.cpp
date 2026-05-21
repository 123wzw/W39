#include "instructions.h"
#include <iostream>
#include <iomanip>
#include <sstream>

Instruction Instructions::decode(uint32_t instr) {
    Instruction inst;
    inst.raw = instr;
    inst.opcode = instr & 0x7F;
    inst.rd = (instr >> 7) & 0x1F;
    inst.rs1 = (instr >> 15) & 0x1F;
    inst.rs2 = (instr >> 20) & 0x1F;
    inst.funct3 = (instr >> 12) & 0x7;
    inst.funct7 = (instr >> 25) & 0x7F;

    inst.imm_i = signExtend((instr >> 20) & 0xFFF, 12);
    inst.imm_s = signExtend(((instr >> 25) << 5) | ((instr >> 7) & 0x1F), 12);

    int32_t imm_b = 0;
    imm_b = ((int32_t)(instr & (1u << 31))) >> 19;
    imm_b |= ((instr >> 7) & 0x1) << 11;
    imm_b |= ((instr >> 25) & 0x3F) << 5;
    imm_b |= ((instr >> 8) & 0xF) << 1;
    inst.imm_b = imm_b;

    inst.imm_u = instr & 0xFFFFF000;

    int32_t imm_j = 0;
    imm_j = ((int32_t)(instr & (1u << 31))) >> 11;
    imm_j |= instr & 0x000FF000;
    imm_j |= ((instr >> 20) & 0x1) << 11;
    imm_j |= ((instr >> 21) & 0x3FF) << 1;
    inst.imm_j = imm_j;

    return inst;
}

int32_t Instructions::signExtend(uint32_t value, int bits) {
    uint32_t mask = 1 << (bits - 1);
    return (value ^ mask) - mask;
}

void Instructions::execute(CPU& cpu, const Instruction& inst, bool& halt) {
    cpu.regs[0] = 0;

    switch (inst.opcode) {
        case OP_OP:
            executeRType(cpu, inst);
            cpu.pc += 4;
            break;
        case OP_OP_IMM:
            if (inst.funct3 == FUNCT3_SLLI || inst.funct3 == FUNCT3_SRI) {
                uint32_t shamt = inst.rs2;
                Instruction temp = inst;
                if (inst.funct3 == FUNCT3_SRI && (inst.funct7 & 0x20)) {
                    cpu.regs[inst.rd] = ((int32_t)cpu.regs[inst.rs1]) >> shamt;
                } else if (inst.funct3 == FUNCT3_SRI) {
                    cpu.regs[inst.rd] = cpu.regs[inst.rs1] >> shamt;
                } else {
                    cpu.regs[inst.rd] = cpu.regs[inst.rs1] << shamt;
                }
            } else {
                executeIType(cpu, inst, halt);
            }
            cpu.pc += 4;
            break;
        case OP_LOAD:
            executeLoad(cpu, inst);
            cpu.pc += 4;
            break;
        case OP_STORE:
            executeStore(cpu, inst);
            cpu.pc += 4;
            break;
        case OP_BRANCH:
            executeBType(cpu, inst);
            break;
        case OP_LUI:
            cpu.regs[inst.rd] = inst.imm_u;
            cpu.pc += 4;
            break;
        case OP_AUIPC:
            cpu.regs[inst.rd] = cpu.pc + inst.imm_u;
            cpu.pc += 4;
            break;
        case OP_JAL:
            cpu.regs[inst.rd] = cpu.pc + 4;
            cpu.pc = (uint32_t)((int32_t)cpu.pc + inst.imm_j);
            break;
        case OP_JALR:
            cpu.regs[inst.rd] = cpu.pc + 4;
            cpu.pc = (cpu.regs[inst.rs1] + (uint32_t)inst.imm_i) & ~1u;
            break;
        case OP_SYSTEM:
            executeSystem(cpu, inst, halt);
            cpu.pc += 4;
            break;
        default:
            std::cerr << "Unknown opcode: 0x" << std::hex << (int)inst.opcode << std::dec << std::endl;
            halt = true;
            break;
    }

    cpu.regs[0] = 0;
}

void Instructions::executeRType(CPU& cpu, const Instruction& inst) {
    uint32_t rs1 = cpu.regs[inst.rs1];
    uint32_t rs2 = cpu.regs[inst.rs2];

    switch (inst.funct3) {
        case FUNCT3_ADD:
            if (inst.funct7 & 0x20) {
                cpu.regs[inst.rd] = rs1 - rs2;
            } else {
                cpu.regs[inst.rd] = rs1 + rs2;
            }
            break;
        case FUNCT3_SLL:
            cpu.regs[inst.rd] = rs1 << (rs2 & 0x1F);
            break;
        case FUNCT3_SLT:
            cpu.regs[inst.rd] = ((int32_t)rs1 < (int32_t)rs2) ? 1 : 0;
            break;
        case FUNCT3_SLTU:
            cpu.regs[inst.rd] = (rs1 < rs2) ? 1 : 0;
            break;
        case FUNCT3_XOR:
            cpu.regs[inst.rd] = rs1 ^ rs2;
            break;
        case FUNCT3_SR:
            if (inst.funct7 & 0x20) {
                cpu.regs[inst.rd] = ((int32_t)rs1) >> (rs2 & 0x1F);
            } else {
                cpu.regs[inst.rd] = rs1 >> (rs2 & 0x1F);
            }
            break;
        case FUNCT3_OR:
            cpu.regs[inst.rd] = rs1 | rs2;
            break;
        case FUNCT3_AND:
            cpu.regs[inst.rd] = rs1 & rs2;
            break;
    }
}

void Instructions::executeIType(CPU& cpu, const Instruction& inst, bool& halt) {
    uint32_t rs1 = cpu.regs[inst.rs1];
    int32_t imm = inst.imm_i;

    switch (inst.funct3) {
        case FUNCT3_ADDI:
            cpu.regs[inst.rd] = rs1 + imm;
            break;
        case FUNCT3_SLTI:
            cpu.regs[inst.rd] = ((int32_t)rs1 < imm) ? 1 : 0;
            break;
        case FUNCT3_SLTIU:
            cpu.regs[inst.rd] = (rs1 < (uint32_t)imm) ? 1 : 0;
            break;
        case FUNCT3_XORI:
            cpu.regs[inst.rd] = rs1 ^ imm;
            break;
        case FUNCT3_ORI:
            cpu.regs[inst.rd] = rs1 | imm;
            break;
        case FUNCT3_ANDI:
            cpu.regs[inst.rd] = rs1 & imm;
            break;
        default:
            std::cerr << "Unknown I-type funct3: " << (int)inst.funct3 << std::endl;
            halt = true;
            break;
    }
}

void Instructions::executeLoad(CPU& cpu, const Instruction& inst) {
    uint32_t addr = cpu.regs[inst.rs1] + inst.imm_i;

    switch (inst.funct3) {
        case FUNCT3_LB:
            cpu.regs[inst.rd] = signExtend(cpu.readMem8(addr), 8);
            break;
        case FUNCT3_LH:
            cpu.regs[inst.rd] = signExtend(cpu.readMem16(addr), 16);
            break;
        case FUNCT3_LW:
            cpu.regs[inst.rd] = cpu.readMem32(addr);
            break;
        case FUNCT3_LBU:
            cpu.regs[inst.rd] = cpu.readMem8(addr);
            break;
        case FUNCT3_LHU:
            cpu.regs[inst.rd] = cpu.readMem16(addr);
            break;
    }
}

void Instructions::executeStore(CPU& cpu, const Instruction& inst) {
    uint32_t addr = cpu.regs[inst.rs1] + inst.imm_s;
    uint32_t value = cpu.regs[inst.rs2];

    switch (inst.funct3) {
        case FUNCT3_SB:
            cpu.writeMem8(addr, value & 0xFF);
            break;
        case FUNCT3_SH:
            cpu.writeMem16(addr, value & 0xFFFF);
            break;
        case FUNCT3_SW:
            cpu.writeMem32(addr, value);
            break;
    }
}

void Instructions::executeBType(CPU& cpu, const Instruction& inst) {
    uint32_t rs1 = cpu.regs[inst.rs1];
    uint32_t rs2 = cpu.regs[inst.rs2];
    bool taken = false;

    switch (inst.funct3) {
        case FUNCT3_BEQ:
            taken = (rs1 == rs2);
            break;
        case FUNCT3_BNE:
            taken = (rs1 != rs2);
            break;
        case FUNCT3_BLT:
            taken = ((int32_t)rs1 < (int32_t)rs2);
            break;
        case FUNCT3_BGE:
            taken = ((int32_t)rs1 >= (int32_t)rs2);
            break;
        case FUNCT3_BLTU:
            taken = (rs1 < rs2);
            break;
        case FUNCT3_BGEU:
            taken = (rs1 >= rs2);
            break;
    }

    if (taken) {
        cpu.pc = (uint32_t)((int32_t)cpu.pc + inst.imm_b);
    } else {
        cpu.pc += 4;
    }
}

void Instructions::executeSystem(CPU& cpu, const Instruction& inst, bool& halt) {
    if (inst.funct3 == 0) {
        uint32_t csr = (inst.raw >> 20) & 0xFFF;
        if (csr == 0) {
            halt = true;
        }
    }
}

std::string Instructions::disassemble(const Instruction& inst) {
    std::ostringstream oss;

    switch (inst.opcode) {
        case OP_OP: {
            const char* name = "unknown";
            switch (inst.funct3) {
                case FUNCT3_ADD: name = (inst.funct7 & 0x20) ? "sub" : "add"; break;
                case FUNCT3_SLL: name = "sll"; break;
                case FUNCT3_SLT: name = "slt"; break;
                case FUNCT3_SLTU: name = "sltu"; break;
                case FUNCT3_XOR: name = "xor"; break;
                case FUNCT3_SR: name = (inst.funct7 & 0x20) ? "sra" : "srl"; break;
                case FUNCT3_OR: name = "or"; break;
                case FUNCT3_AND: name = "and"; break;
            }
            oss << name << " x" << (int)inst.rd << ", x" << (int)inst.rs1 << ", x" << (int)inst.rs2;
            break;
        }
        case OP_OP_IMM: {
            const char* name = "unknown";
            switch (inst.funct3) {
                case FUNCT3_ADDI: name = "addi"; break;
                case FUNCT3_SLLI: name = "slli"; break;
                case FUNCT3_SLTI: name = "slti"; break;
                case FUNCT3_SLTIU: name = "sltiu"; break;
                case FUNCT3_XORI: name = "xori"; break;
                case FUNCT3_SRI: name = (inst.funct7 & 0x20) ? "srai" : "srli"; break;
                case FUNCT3_ORI: name = "ori"; break;
                case FUNCT3_ANDI: name = "andi"; break;
            }
            if (inst.funct3 == FUNCT3_SLLI || inst.funct3 == FUNCT3_SRI) {
                oss << name << " x" << (int)inst.rd << ", x" << (int)inst.rs1 << ", " << (int)inst.rs2;
            } else {
                oss << name << " x" << (int)inst.rd << ", x" << (int)inst.rs1 << ", " << inst.imm_i;
            }
            break;
        }
        case OP_LOAD: {
            const char* name = "unknown";
            switch (inst.funct3) {
                case FUNCT3_LB: name = "lb"; break;
                case FUNCT3_LH: name = "lh"; break;
                case FUNCT3_LW: name = "lw"; break;
                case FUNCT3_LBU: name = "lbu"; break;
                case FUNCT3_LHU: name = "lhu"; break;
            }
            oss << name << " x" << (int)inst.rd << ", " << inst.imm_i << "(x" << (int)inst.rs1 << ")";
            break;
        }
        case OP_STORE: {
            const char* name = "unknown";
            switch (inst.funct3) {
                case FUNCT3_SB: name = "sb"; break;
                case FUNCT3_SH: name = "sh"; break;
                case FUNCT3_SW: name = "sw"; break;
            }
            oss << name << " x" << (int)inst.rs2 << ", " << inst.imm_s << "(x" << (int)inst.rs1 << ")";
            break;
        }
        case OP_BRANCH: {
            const char* name = "unknown";
            switch (inst.funct3) {
                case FUNCT3_BEQ: name = "beq"; break;
                case FUNCT3_BNE: name = "bne"; break;
                case FUNCT3_BLT: name = "blt"; break;
                case FUNCT3_BGE: name = "bge"; break;
                case FUNCT3_BLTU: name = "bltu"; break;
                case FUNCT3_BGEU: name = "bgeu"; break;
            }
            oss << name << " x" << (int)inst.rs1 << ", x" << (int)inst.rs2 << ", 0x" << std::hex << inst.imm_b << std::dec;
            break;
        }
        case OP_LUI:
            oss << "lui x" << (int)inst.rd << ", 0x" << std::hex << (inst.imm_u >> 12) << std::dec;
            break;
        case OP_AUIPC:
            oss << "auipc x" << (int)inst.rd << ", 0x" << std::hex << (inst.imm_u >> 12) << std::dec;
            break;
        case OP_JAL:
            oss << "jal x" << (int)inst.rd << ", 0x" << std::hex << inst.imm_j << std::dec;
            break;
        case OP_JALR:
            oss << "jalr x" << (int)inst.rd << ", " << inst.imm_i << "(x" << (int)inst.rs1 << ")";
            break;
        case OP_SYSTEM:
            oss << "ecall/ebreak";
            break;
        default:
            oss << "unknown";
            break;
    }

    return oss.str();
}

#pragma once
#include <cstdint>
#include <string>
#include "cpu.h"

enum Opcode : uint8_t {
    OP_LOAD = 0x03,
    OP_LOAD_FP = 0x07,
    OP_MISC_MEM = 0x0F,
    OP_OP_IMM = 0x13,
    OP_AUIPC = 0x17,
    OP_OP_IMM_32 = 0x1B,
    OP_STORE = 0x23,
    OP_STORE_FP = 0x27,
    OP_AMO = 0x2F,
    OP_OP = 0x33,
    OP_LUI = 0x37,
    OP_OP_32 = 0x3B,
    OP_MADD = 0x43,
    OP_MSUB = 0x47,
    OP_NMSUB = 0x4B,
    OP_NMADD = 0x4F,
    OP_OP_FP = 0x53,
    OP_BRANCH = 0x63,
    OP_JALR = 0x67,
    OP_JAL = 0x6F,
    OP_SYSTEM = 0x73
};

enum Funct3 : uint8_t {
    FUNCT3_BEQ = 0x0,
    FUNCT3_BNE = 0x1,
    FUNCT3_BLT = 0x4,
    FUNCT3_BGE = 0x5,
    FUNCT3_BLTU = 0x6,
    FUNCT3_BGEU = 0x7,
    FUNCT3_LB = 0x0,
    FUNCT3_LH = 0x1,
    FUNCT3_LW = 0x2,
    FUNCT3_LBU = 0x4,
    FUNCT3_LHU = 0x5,
    FUNCT3_SB = 0x0,
    FUNCT3_SH = 0x1,
    FUNCT3_SW = 0x2,
    FUNCT3_ADDI = 0x0,
    FUNCT3_SLLI = 0x1,
    FUNCT3_SLTI = 0x2,
    FUNCT3_SLTIU = 0x3,
    FUNCT3_XORI = 0x4,
    FUNCT3_SRI = 0x5,
    FUNCT3_ORI = 0x6,
    FUNCT3_ANDI = 0x7,
    FUNCT3_ADD = 0x0,
    FUNCT3_SUB = 0x0,
    FUNCT3_SLL = 0x1,
    FUNCT3_SLT = 0x2,
    FUNCT3_SLTU = 0x3,
    FUNCT3_XOR = 0x4,
    FUNCT3_SR = 0x5,
    FUNCT3_OR = 0x6,
    FUNCT3_AND = 0x7
};

enum Funct7 : uint8_t {
    FUNCT7_SUB_SRA = 0x20,
    FUNCT7_ADD_SRL = 0x00
};

struct Instruction {
    uint32_t raw;
    uint8_t opcode;
    uint8_t rd;
    uint8_t rs1;
    uint8_t rs2;
    uint8_t funct3;
    uint8_t funct7;
    int32_t imm_i;
    int32_t imm_s;
    int32_t imm_b;
    int32_t imm_u;
    int32_t imm_j;
    std::string mnemonic;
};

class Instructions {
public:
    static Instruction decode(uint32_t instruction);
    static void execute(CPU& cpu, const Instruction& inst, bool& halt);
    static std::string disassemble(const Instruction& inst);

private:
    static int32_t signExtend(uint32_t value, int bits);
    static void executeRType(CPU& cpu, const Instruction& inst);
    static void executeIType(CPU& cpu, const Instruction& inst, bool& halt);
    static void executeSType(CPU& cpu, const Instruction& inst);
    static void executeBType(CPU& cpu, const Instruction& inst);
    static void executeUType(CPU& cpu, const Instruction& inst);
    static void executeJType(CPU& cpu, const Instruction& inst);
    static void executeLoad(CPU& cpu, const Instruction& inst);
    static void executeStore(CPU& cpu, const Instruction& inst);
    static void executeSystem(CPU& cpu, const Instruction& inst, bool& halt);
};

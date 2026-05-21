# RISC-V RV32I 指令集模拟器

这是一个用 C++ 编写的 RISC-V RV32I 基础整数指令集模拟器。

## 功能特性

- 支持 RV32I 基础整数指令集的所有指令
- 支持读取和解析 ELF 格式的可执行文件
- 模拟 CPU 的取指、解码、执行完整周期
- 每条指令执行后打印寄存器状态
- 支持反汇编显示指令

## 支持的指令

### 寄存器-寄存器运算
ADD, SUB, SLL, SLT, SLTU, XOR, SRL, SRA, OR, AND

### 立即数运算
ADDI, SLLI, SLTI, SLTIU, XORI, SRLI, SRAI, ORI, ANDI

### 加载指令
LB, LH, LW, LBU, LHU

### 存储指令
SB, SH, SW

### 分支指令
BEQ, BNE, BLT, BGE, BLTU, BGEU

### 跳转指令
JAL, JALR

### 其他指令
LUI, AUIPC, ECALL, EBREAK

## 内存映射 I/O (MMIO)

模拟器支持内存映射 I/O，用于与外部设备交互。

### 支持的 MMIO 地址

| 地址 | 功能 | 描述 |
|------|------|------|
| `0x10000000` | 控制台输出 | 向该地址写入一个字节，会将其作为 ASCII 字符输出到控制台 |

### 使用示例

在 RISC-V 汇编中输出字符：
```asm
addi    x1, x0, 72         # 'H' 的 ASCII 码
addi    x2, x0, 0x10000000 # MMIO 控制台地址
sw      x1, 0(x2)          # 输出 'H'
```

## 编译方法

### 使用 CMake
```bash
mkdir build
cd build
cmake ..
make
```

### 直接使用 g++
```bash
g++ -std=c++17 -o riscv_sim main.cpp elf_parser.cpp cpu.cpp instructions.cpp
g++ -std=c++17 -o test_simulator test_simulator.cpp cpu.cpp instructions.cpp
```

### 使用 MSVC (Windows)
```bash
cl /EHsc /std:c++17 main.cpp elf_parser.cpp cpu.cpp instructions.cpp
```

## 使用方法

### 运行 ELF 文件
```bash
./riscv_sim <elf_file> [max_instructions]
```

参数说明：
- `elf_file`: RISC-V 32位 ELF 可执行文件路径
- `max_instructions`: 最大执行指令数（可选，默认 1,000,000）

### 运行测试
```bash
./test_simulator
```

## 输出说明

模拟器会输出每条指令执行的详细信息：
- 指令序号
- PC (程序计数器) 值
- 指令机器码
- 反汇编后的指令助记符
- 执行后的所有寄存器状态

## 文件结构

- `main.cpp` - 主程序入口，模拟器主循环
- `elf_parser.h/cpp` - ELF 文件解析器
- `cpu.h/cpp` - CPU 状态和内存模型
- `instructions.h/cpp` - 指令解码和执行逻辑
- `test_simulator.cpp` - 单元测试程序
- `CMakeLists.txt` - CMake 构建配置

## 示例输出

```
[     0] PC=0x00010074 | Instr=0xff010113 | addi x2, x2, -16           
Registers:
 zero ( 0): 0x00000000   ra ( 1): 0x00000000   sp ( 2): 0x0ffff000   gp ( 3): 0x00000000  
   tp ( 4): 0x00000000   t0 ( 5): 0x00000000   t1 ( 6): 0x00000000   t2 ( 7): 0x00000000  
   s0 ( 8): 0x00000000   s1 ( 9): 0x00000000   a0 (10): 0x00000000   a1 (11): 0x00000000  
...
```

## 生成测试用 ELF 文件

使用 RISC-V 工具链编译汇编程序：

```bash
riscv32-unknown-elf-gcc -nostdlib -o test.elf test.s
riscv32-unknown-elf-objcopy -O binary test.elf test.bin
```

# RISC-V RV32I 测试程序示例
# 使用 riscv32-unknown-elf-gcc 编译:
# riscv32-unknown-elf-gcc -nostdlib -o test.elf test.s

    .section .text
    .globl _start
_start:
    # 测试 ADDI
    addi    x1, x0, 10      # x1 = 10
    addi    x2, x0, 20      # x2 = 20
    
    # 测试 ADD/SUB
    add     x3, x1, x2      # x3 = x1 + x2 = 30
    sub     x4, x2, x1      # x4 = x2 - x1 = 10
    
    # 测试位运算
    addi    x5, x0, 0xFF    # x5 = 0xFF
    addi    x6, x0, 0xF0    # x6 = 0xF0
    and     x7, x5, x6      # x7 = 0xF0
    or      x8, x5, x6      # x8 = 0xFF
    xor     x9, x5, x6      # x9 = 0x0F
    
    # 测试移位
    addi    x10, x0, 1      # x10 = 1
    slli    x11, x10, 4     # x11 = 16
    srli    x12, x11, 2     # x12 = 4
    
    # 测试 SLT
    slt     x13, x1, x2     # x13 = 1 (10 < 20)
    slt     x14, x2, x1     # x14 = 0 (20 < 10 is false)
    
    # 测试 LUI
    lui     x15, 0x1000     # x15 = 0x1000000
    
    # 测试加载/存储
    addi    x16, x0, 0x1000 # 内存地址
    addi    x17, x0, 0xDEAD # 存储值
    sw      x17, 0(x16)     # 存储到内存
    lw      x18, 0(x16)     # 从内存加载
    
    # 测试分支
    addi    x20, x0, 1
    beq     x20, x20, skip  # 应该跳转
    addi    x21, x0, 999    # 不应该执行
skip:
    addi    x21, x0, 123    # x21 = 123
    
    # 测试循环
    addi    x22, x0, 0      # 计数器
    addi    x23, x0, 5      # 循环次数
loop:
    addi    x22, x22, 1     # 计数器加1
    bne     x22, x23, loop  # 循环直到 x22 == 5
    
    # 测试 MMIO 输出 "Hello\n"
    addi    x24, x0, 0x10000000  # MMIO 控制台地址
    addi    x25, x0, 72     # 'H'
    sw      x25, 0(x24)
    addi    x25, x0, 101    # 'e'
    sw      x25, 0(x24)
    addi    x25, x0, 108    # 'l'
    sw      x25, 0(x24)
    addi    x25, x0, 108    # 'l'
    sw      x25, 0(x24)
    addi    x25, x0, 111    # 'o'
    sw      x25, 0(x24)
    addi    x25, x0, 10     # '\n'
    sw      x25, 0(x24)
    
    # 程序结束
    ecall                   # 触发系统调用，结束模拟

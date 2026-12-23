
#ifndef __INSTRUCTIONS_H__
#define __INSTRUCTIONS_H__

#include <stdio.h>
#include <stddef.h>

#define TRUE 1
#define FALSE 0
#define INT_SIZE 4
#define CHAR_SIZE 4
#define MAX_SYM_LEN 40
#define MAX_INSTRUCTION_LEN 128

/* RISC-V opcodes */
typedef enum {
    RV_LABEL,

    /* R-type */
    RV_ADD,
    RV_SUB,
    RV_MUL,
    RV_DIV,
    RV_REM,

    /* I-type */
    RV_ADDI,
    RV_SLLI,

    /* Pseudo-instructions */
    RV_LI,
    RV_LA,
    RV_MV,
    RV_NEG,

    /* Memory */
    RV_LW,
    RV_SW,

    /* Conditional branches */
    RV_BEQ,
    RV_BNE,
    RV_BLT,
    RV_BGE,
    RV_BGT,
    RV_BLE,

    /* Jump and function return */
    RV_J,
    RV_JAL,
    RV_JR,
    RV_RET,

    /* System */
    RV_ECALL
} OpCode;

/* RISC-V registers */
typedef enum {
    R_ZERO,
    R_RA,
    R_SP,
    R_GP,
    R_TP,

    R_T0,
    R_T1,
    R_T2,

    R_FP,       /* Alias of s0 / x8 */
    R_S1,

    R_A0,
    R_A1,
    R_A2,
    R_A3,
    R_A4,
    R_A5,
    R_A6,
    R_A7,

    R_S2,
    R_S3,
    R_S4,
    R_S5,
    R_S6,
    R_S7,
    R_S8,
    R_S9,
    R_S10,
    R_S11,

    R_T3,
    R_T4,
    R_T5,
    R_T6,

    R_NONE
} Register;

/* Instruction representation */
typedef struct {
    OpCode op;
    Register rd;
    Register rs1;
    Register rs2;
    int immediate;
    /* Label or symbol name */
    char sym[MAX_SYM_LEN + 1];
} Instruction;

/* Code block */
typedef struct {
    Instruction* code;
    int codeSize;
    int maxSize;
} CodeBlock;

typedef int CodeAddress;

/* CodeBlock management */
CodeBlock* createCodeBlock(int maxSize);
void freeCodeBlock(CodeBlock* codeBlock);

/* Instruction information */
const char* getRegisterName(Register reg);
const char* getOpName(OpCode op);

/* Instruction construction */
Instruction makeInstruction(
    OpCode op,
    Register rd,
    Register rs1,
    Register rs2,
    int immediate,
    const char* sym
);

/* Generic instruction emission */
Instruction* emitCode(
    CodeBlock* codeBlock,
    const Instruction* instruction
);

/* Instruction emission helpers */
Instruction* emitR(
    CodeBlock* cb,
    OpCode op,
    Register rd,
    Register rs1,
    Register rs2
);

Instruction* emitI(
    CodeBlock* cb,
    OpCode op,
    Register rd,
    Register rs1,
    int immediate
);

Instruction* emitLW(CodeBlock* cb, Register rd, int offset, Register base);
Instruction* emitSW(CodeBlock* cb, Register src, int offset, Register base);

Instruction* emitLi(CodeBlock* cb, Register rd, int immediate);
Instruction* emitLa(CodeBlock* cb, Register rd, const char* symbol);
Instruction* emitMv(CodeBlock* cb, Register rd, Register rs);
Instruction* emitNeg(CodeBlock* cb, Register rd, Register rs);

Instruction* emitBranch(
    CodeBlock* cb,
    OpCode op,
    Register rs1,
    Register rs2,
    const char* label
);

Instruction* emitJ(CodeBlock* cb, const char* label);
Instruction* emitJal(CodeBlock* cb, Register rd, const char* label);
Instruction* emitJr(CodeBlock* cb, Register rs);
Instruction* emitRet(CodeBlock* cb);
Instruction* emitEcall(CodeBlock* cb);
Instruction* emitLabel(CodeBlock* cb, const char* label);

/* Instruction formatting and output */
int formatInstruction(
    const Instruction* instruction,
    char* buffer,
    size_t bufferSize
);

void writeInstruction(const Instruction* instruction, FILE* file);
void printInstruction(const Instruction* instruction);
void printCodeBlock(const CodeBlock* codeBlock);
void saveCode(const CodeBlock* codeBlock, FILE* file);

#endif

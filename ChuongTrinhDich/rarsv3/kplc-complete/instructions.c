
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "instructions.h"

/* Register names */

static const char* registerNames[] = {
    "zero", "ra", "sp", "gp", "tp",
    "t0", "t1", "t2",
    "s0", "s1",
    "a0", "a1", "a2", "a3",
    "a4", "a5", "a6", "a7",
    "s2", "s3", "s4", "s5",
    "s6", "s7", "s8", "s9",
    "s10", "s11",
    "t3", "t4", "t5", "t6"
};

const char* getRegisterName(Register reg) {
    if (reg < R_ZERO || reg > R_T6)
        return "<unknown-register>";

    return registerNames[reg];
}

/* Opcode names */

const char* getOpName(OpCode op) {
    switch (op) {
        case RV_LABEL: return "label";

        case RV_ADD: return "add";
        case RV_SUB: return "sub";
        case RV_MUL: return "mul";
        case RV_DIV: return "div";
        case RV_REM: return "rem";

        case RV_ADDI: return "addi";
        case RV_SLLI: return "slli";

        case RV_LI: return "li";
        case RV_LA: return "la";
        case RV_MV: return "mv";
        case RV_NEG: return "neg";

        case RV_LW: return "lw";
        case RV_SW: return "sw";

        case RV_BEQ: return "beq";
        case RV_BNE: return "bne";
        case RV_BLT: return "blt";
        case RV_BGE: return "bge";
        case RV_BGT: return "bgt";
        case RV_BLE: return "ble";

        case RV_J: return "j";
        case RV_JAL: return "jal";
        case RV_JR: return "jalr";
        case RV_RET: return "ret";

        case RV_ECALL: return "ecall";

        default: return "<unknown-op>";
    }
}

/* CodeBlock management */
CodeBlock* createCodeBlock(int maxSize) {
    CodeBlock* codeBlock;
    if (maxSize <= 0)
        return NULL;
    codeBlock = malloc(sizeof(CodeBlock));
    if (codeBlock == NULL)
        return NULL;
    codeBlock->code = malloc(maxSize * sizeof(Instruction));
    if (codeBlock->code == NULL) {
        free(codeBlock);
        return NULL;
    }
    codeBlock->codeSize = 0;
    codeBlock->maxSize = maxSize;
    return codeBlock;
}

void freeCodeBlock(CodeBlock* codeBlock) {
    if (codeBlock == NULL)
        return;
    free(codeBlock->code);
    free(codeBlock);
}

/* Instruction construction */

Instruction makeInstruction(OpCode op, Register rd, Register rs1, Register rs2, int immediate, const char* sym) {
    Instruction instruction;
    instruction.op = op;
    instruction.rd = rd;
    instruction.rs1 = rs1;
    instruction.rs2 = rs2;
    instruction.immediate = immediate;
    instruction.sym[0] = '\0';
    if (sym != NULL) {
        snprintf(instruction.sym, sizeof(instruction.sym), "%s", sym);
    }
    return instruction;
}

/* Generic instruction emission */
Instruction* emitCode(CodeBlock* codeBlock, const Instruction* instruction) {
    Instruction* destination;
    if (codeBlock == NULL || instruction == NULL)
        return NULL;
    if (codeBlock->codeSize >= codeBlock->maxSize)
        return NULL;
    destination = &codeBlock->code[codeBlock->codeSize];
    *destination = *instruction;
    codeBlock->codeSize++;
    return destination;
}

/* Instruction emission helpers */

Instruction* emitR(CodeBlock* cb, OpCode op, Register rd, Register rs1, Register rs2) {
    Instruction instruction = makeInstruction(op, rd, rs1, rs2, 0, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitI(CodeBlock* cb, OpCode op, Register rd, Register rs1, int immediate) {
    Instruction instruction = makeInstruction(op, rd, rs1, R_NONE, immediate, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitLW(CodeBlock* cb, Register rd, int offset, Register base) {
    Instruction instruction = makeInstruction(RV_LW, rd, base, R_NONE, offset, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitSW(CodeBlock* cb, Register src, int offset, Register base) {
    Instruction instruction = makeInstruction(RV_SW, src, base, R_NONE, offset, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitLi(CodeBlock* cb, Register rd, int immediate) {
    Instruction instruction = makeInstruction(RV_LI, rd, R_NONE, R_NONE, immediate, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitLa(CodeBlock* cb, Register rd, const char* symbol) {
    Instruction instruction = makeInstruction(RV_LA, rd, R_NONE, R_NONE, 0, symbol);
    return emitCode(cb, &instruction);
}

Instruction* emitMv(CodeBlock* cb, Register rd, Register rs) {
    Instruction instruction = makeInstruction(RV_MV, rd, rs, R_NONE, 0, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitNeg(CodeBlock* cb, Register rd, Register rs) {
    Instruction instruction = makeInstruction(RV_NEG, rd, rs, R_NONE, 0, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitBranch(CodeBlock* cb, OpCode op, Register rs1, Register rs2, const char* label) {
    Instruction instruction = makeInstruction(op, R_NONE, rs1, rs2, 0, label);
    return emitCode(cb, &instruction);
}

Instruction* emitJ(CodeBlock* cb, const char* label) {
    Instruction instruction = makeInstruction(RV_J, R_NONE, R_NONE, R_NONE, 0, label);
    return emitCode(cb, &instruction);
}

Instruction* emitJal(CodeBlock* cb, Register rd, const char* label) {
    Instruction instruction = makeInstruction(RV_JAL, rd, R_NONE, R_NONE, 0, label);
    return emitCode(cb, &instruction);
}

Instruction* emitJr(CodeBlock* cb, Register rs) {
    Instruction instruction = makeInstruction(RV_JR, R_NONE, rs, R_NONE, 0, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitRet(CodeBlock* cb) {
    Instruction instruction = makeInstruction(RV_RET, R_NONE, R_NONE, R_NONE, 0, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitEcall(CodeBlock* cb) {
    Instruction instruction = makeInstruction(RV_ECALL, R_NONE, R_NONE, R_NONE, 0, NULL);
    return emitCode(cb, &instruction);
}

Instruction* emitLabel(CodeBlock* cb, const char* label) {
    Instruction instruction = makeInstruction(RV_LABEL, R_NONE, R_NONE, R_NONE, 0, label);
    return emitCode(cb, &instruction);
}

/* Instruction formatting */

int formatInstruction(const Instruction* in, char* buffer, size_t bufferSize) {
    const char* opName;
    if (buffer == NULL || bufferSize == 0) return -1;
    buffer[0] = '\0';
    if (in == NULL) return -1;
    opName = getOpName(in->op);
    switch (in->op) {
        case RV_LABEL:
            return snprintf(buffer, bufferSize, "%s:", in->sym);
        case RV_ADD:
        case RV_SUB:
        case RV_MUL:
        case RV_DIV:
        case RV_REM:
            return snprintf(buffer, bufferSize, "    %s %s, %s, %s", opName, getRegisterName(in->rd), getRegisterName(in->rs1), getRegisterName(in->rs2));
        case RV_ADDI:
        case RV_SLLI:
            return snprintf(buffer, bufferSize, "    %s %s, %s, %d", opName, getRegisterName(in->rd), getRegisterName(in->rs1), in->immediate);
        case RV_LI:
            return snprintf(buffer, bufferSize, "    li %s, %d", getRegisterName(in->rd), in->immediate);
        case RV_LA:
            return snprintf(buffer, bufferSize, "    la %s, %s", getRegisterName(in->rd), in->sym);
        case RV_MV:
        case RV_NEG:
            return snprintf(buffer, bufferSize, "    %s %s, %s", opName, getRegisterName(in->rd), getRegisterName(in->rs1));
        case RV_LW:
            return snprintf(buffer, bufferSize, "    lw %s, %d(%s)", getRegisterName(in->rd), in->immediate, getRegisterName(in->rs1));
        case RV_SW:
            return snprintf(buffer, bufferSize, "    sw %s, %d(%s)", getRegisterName(in->rd), in->immediate, getRegisterName(in->rs1));
        case RV_BEQ:
        case RV_BNE:
        case RV_BLT:
        case RV_BGE:
        case RV_BGT:
        case RV_BLE:
            return snprintf(buffer, bufferSize, "    %s %s, %s, %s", opName, getRegisterName(in->rs1), getRegisterName(in->rs2), in->sym);
        case RV_J:
            return snprintf(buffer, bufferSize, "    j %s", in->sym);
        case RV_JAL:
            return snprintf(buffer, bufferSize, "    jal %s, %s", getRegisterName(in->rd), in->sym);
        case RV_JR:
            return snprintf(buffer, bufferSize, "    jalr zero, 0(%s)", getRegisterName(in->rs1));
        case RV_RET:
            return snprintf(buffer, bufferSize, "    ret");
        case RV_ECALL:
            return snprintf(buffer, bufferSize, "    ecall");
        default:
            return snprintf(buffer, bufferSize, "    # Unknown instruction");
    }
}

/* Instruction output */

void writeInstruction(const Instruction* instruction, FILE* file) {
    char buffer[MAX_INSTRUCTION_LEN];
    if (instruction == NULL || file == NULL) return;
    if (formatInstruction(instruction, buffer, sizeof(buffer)) < 0) {
        return;
    }
    fprintf(file, "%s", buffer);
}

void printInstruction(const Instruction* instruction) {
    writeInstruction(instruction, stdout);
}

void printCodeBlock(const CodeBlock* codeBlock) {
    int i;
    if (codeBlock == NULL) return;
    for (i = 0; i < codeBlock->codeSize; i++) {
        printf("%d: ", i);
        printInstruction(&codeBlock->code[i]);
        printf("\n");
    }
}

void saveCode(const CodeBlock* codeBlock, FILE* file) {
    int i;
    if (codeBlock == NULL || file == NULL)
        return;
    for (i = 0; i < codeBlock->codeSize; i++) {
        writeInstruction(&codeBlock->code[i], file);
        fprintf(file, "\n");
    }
}

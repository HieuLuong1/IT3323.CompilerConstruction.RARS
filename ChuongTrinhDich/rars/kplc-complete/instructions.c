/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */
#include <stdio.h>
#include <stdlib.h>
#include "instructions.h"
#include "codegen.h"

#define MAX_BLOCK 50

CodeBlock* createCodeBlock(int maxSize) {
  CodeBlock* codeBlock = (CodeBlock*) malloc(sizeof(CodeBlock));

  codeBlock->code = (Instruction*) malloc(maxSize * sizeof(Instruction));
  codeBlock->codeSize = 0;
  codeBlock->maxSize = maxSize;
  return codeBlock;
}

void freeCodeBlock(CodeBlock* codeBlock) {
  free(codeBlock->code);
  free(codeBlock);
}

int emitCode(CodeBlock* codeBlock, enum OpCode op, int rd, int rs1, int rs2, int immediate, int label) {
  if (codeBlock->codeSize >= codeBlock->maxSize) return 0;
  Instruction* bottom = codeBlock->code + codeBlock->codeSize;

  bottom->op = op;
  bottom->rd = rd;
  bottom->rs1 = rs1;
  bottom->rs2 = rs2; 
  bottom->immediate = immediate;
  bottom->label = label;
  codeBlock->codeSize ++;
  return 1;
}

int emitLA(CodeBlock* codeBlock, int rd, int level, int offset) { return emitCode(codeBlock, OP_LA, rd, level, -1, offset, -1); }
int emitLV(CodeBlock* codeBlock, int rd, int level, int offset) { return emitCode(codeBlock, OP_LV, rd, level, -1, offset, -1); }
int emitLC(CodeBlock* codeBlock, int rd, WORD constant) { return emitCode(codeBlock, OP_LC, rd, -1, -1, constant, -1); }
int emitLI(CodeBlock* codeBlock, int rd, int rs1) { return emitCode(codeBlock, OP_LI, rd, rs1, -1, -1, -1); }
int emitINT(CodeBlock* codeBlock, WORD delta) { return emitCode(codeBlock, OP_INT, -1, -1, -1, delta, -1); }
int emitDCT(CodeBlock* codeBlock, WORD delta) { return emitCode(codeBlock, OP_DCT, -1, -1, -1, delta, -1); }
void emitPOP(CodeBlock* codeBlock, int rd){
    Instruction* inst = &codeBlock->code[codeBlock->codeSize++];
    inst->op = OP_POP;
    inst->rd = rd;
}
int emitJ(CodeBlock* codeBlock, CodeAddress label) { return emitCode(codeBlock, OP_J, -1, -1, -1, -1, label); }
int emitFJ(CodeBlock* codeBlock, int rs1, CodeAddress label) { return emitCode(codeBlock, OP_FJ, -1, rs1, -1, -1, label); }
int emitHL(CodeBlock* codeBlock) { return emitCode(codeBlock, OP_HL, -1, -1, -1, -1, -1); }
int emitST(CodeBlock* codeBlock, int rs1, int rs2) { return emitCode(codeBlock, OP_ST, -1, rs1, rs2, -1, -1); }
int emitCALL(CodeBlock* codeBlock, int level, CodeAddress label) { return emitCode(codeBlock, OP_CALL, -1, level, -1, -1, label); }
int emitEP(CodeBlock* codeBlock, int frameSize) { return emitCode(codeBlock, OP_EP, -1, -1, -1, frameSize, -1); }
int emitEF(CodeBlock* codeBlock, int frameSize) { return emitCode(codeBlock, OP_EF, -1, -1, -1, frameSize, -1); }
int emitRC(CodeBlock* codeBlock, int rd) { return emitCode(codeBlock, OP_RC, rd, -1, -1, -1, -1); }
int emitRI(CodeBlock* codeBlock, int rd) { return emitCode(codeBlock, OP_RI, rd, -1, -1, -1, -1); }
int emitWRC(CodeBlock* codeBlock, int rd) { return emitCode(codeBlock, OP_WRC, rd, -1, -1, -1, -1); }
int emitWRI(CodeBlock* codeBlock, int rd) { return emitCode(codeBlock, OP_WRI, rd, -1, -1, -1, -1); }
int emitWLN(CodeBlock* codeBlock) { return emitCode(codeBlock, OP_WLN, -1, -1, -1, -1, -1); }
int emitAD(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_AD, rd, rs1, rs2, -1, -1); }
int emitSB(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_SB, rd, rs1, rs2, -1, -1); }
int emitML(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_ML, rd, rs1, rs2, -1, -1); }
int emitDV(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_DV, rd, rs1, rs2, -1, -1); }
int emitNEG(CodeBlock* codeBlock, int rd, int rs1) { return emitCode(codeBlock, OP_NEG, rd, rs1, -1, -1, -1); }
int emitCV(CodeBlock* codeBlock, int rd, int rs1) { return emitCode(codeBlock, OP_CV, rd, rs1, -1, -1, -1); }
int emitEQ(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_EQ, rd, rs1, rs2, -1, -1); }
int emitNE(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_NE, rd, rs1, rs2, -1, -1); }
int emitGT(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_GT, rd, rs1, rs2, -1, -1); }
int emitLT(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_LT, rd, rs1, rs2, -1, -1); }
int emitGE(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_GE, rd, rs1, rs2, -1, -1); }
int emitLE(CodeBlock* codeBlock, int rd, int rs1, int rs2) { return emitCode(codeBlock, OP_LE, rd, rs1, rs2, -1, -1); }

int emitBP(CodeBlock* codeBlock) { return emitCode(codeBlock, OP_BP, -1, -1, -1, -1, -1); }

void printAssemblyInstruction(Instruction* inst, FILE* out){
  switch (inst->op) {
    case OP_LA:
        fprintf(out, "mv %s, s0\n", getRegisterName(inst->rd));
        for(int i = 0; i < inst->rs1; i++){
            fprintf(out, "lw %s, 12(%s)\n", getRegisterName(inst->rd), getRegisterName(inst->rd));
        }
        fprintf(out, "li t6, %d\n", inst->immediate);
        fprintf(out, "add %s, %s, t6\n", getRegisterName(inst->rd), getRegisterName(inst->rd));
        break;
    case OP_LV:
        fprintf(out, "mv %s, s0\n", getRegisterName(inst->rd));
        for (int i = 0; i < inst->rs1; i++) {
            fprintf(out, "lw %s, 12(%s)\n", getRegisterName(inst->rd), getRegisterName(inst->rd));
        }

        fprintf(out, "li t6, %d\n", inst->immediate);
        fprintf(out, "add t6, %s, t6\n", getRegisterName(inst->rd));
        fprintf(out, "lw %s, 0(t6)\n", getRegisterName(inst->rd));
        break;
    case OP_WRI:
        fprintf(out, "mv a0, %s\n", getRegisterName(inst->rd));
        fprintf(out, "li a7, 1\n");
        fprintf(out, "ecall\n");
        break;
    case OP_WRC:
        fprintf(out, "mv a0, %s\n", getRegisterName(inst->rd));
        fprintf(out, "li a7, 11\n");
        fprintf(out, "ecall\n");
        break;
    case OP_WLN:
        fprintf(out, "li a0, 10\n");
        fprintf(out, "li a7, 11\n");
        fprintf(out, "ecall\n");
        break;
    case OP_CALL:
        fprintf(out, "addi sp, sp, -12\n");
        fprintf(out, "sw ra, 0(sp)\n");
        fprintf(out, "sw s0, 4(sp)\n");

        fprintf(out, "mv a1, s0\n");
        for (int i = 0; i < inst->rs1; i++) {
            fprintf(out, "lw a1, 12(a1)\n");
        }
        fprintf(out, "sw a1, 8(sp)\n");
        fprintf(out, "jal ra, L%d\n", inst->label);

        // Restore caller context
        fprintf(out, "lw s0, 4(sp)\n");
        fprintf(out, "lw ra, 0(sp)\n");
        fprintf(out, "addi sp, sp, 12\n");
        break;
        break;
    case OP_RI:
        fprintf(out, "li a7, 5\n");
        fprintf(out, "ecall\n");
        fprintf(out, "mv %s, a0\n", getRegisterName(inst->rd));
        break;
    case OP_RC:
        fprintf(out, "li a7, 12\n");
        fprintf(out, "ecall\n");
        fprintf(out, "mv %s, a0\n", getRegisterName(inst->rd));
        break;
    case OP_LC:
        fprintf(out, "li %s, %d\n", getRegisterName(inst->rd), inst->immediate);
        break;
    case OP_LI:
        fprintf(out, "lw %s, 0(%s)\n", getRegisterName(inst->rd), getRegisterName(inst->rs1));
        break;
    case OP_INT:
        fprintf(out, "li t6, -%d\n", inst->immediate);
        fprintf(out, "add sp, sp, t6\n");
        break;
    case OP_DCT:
        fprintf(out, "li t6, %d\n", inst->immediate);
        fprintf(out, "add sp, sp, t6\n");
        break;
    case OP_J:
        fprintf(out, "j L%d\n", inst->label);
        break;
    case OP_FJ:
        fprintf(out, "beqz %s, L%d\n", getRegisterName(inst->rs1), inst->label);
        break;
    case OP_HL:
        fprintf(out, "li a7, 10\n");
        fprintf(out, "ecall\n");
        break;
    case OP_ST:
        fprintf(out, "sw %s, 0(%s)\n", getRegisterName(inst->rs2), getRegisterName(inst->rs1));
        break;
    case OP_EP:
        fprintf(out, "li t6, %d\n", inst->immediate);
        fprintf(out, "add sp, s0, t6\n");
        fprintf(out, "ret\n");
        break;
    case OP_EF:
        fprintf(out, "lw a0, 0(s0)\n");
        fprintf(out, "li t6, %d\n", inst->immediate);
        fprintf(out, "add sp, s0, t6\n");
        fprintf(out, "ret\n");
        break;
    case OP_AD:
        fprintf(out, "add %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1), getRegisterName(inst->rs2));
        break;
    case OP_SB:
        fprintf(out, "sub %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1), getRegisterName(inst->rs2));        
        break;
    case OP_ML:
        fprintf(out, "mul %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1), getRegisterName(inst->rs2));
        break;
    case OP_DV:
        fprintf(out, "div %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1), getRegisterName(inst->rs2));    
        break;
    case OP_NEG:
        fprintf(out, "neg %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1));
        break;
    case OP_CV:
        fprintf(out, "mv %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1));
        break;
    case OP_EQ:
        fprintf(out, "sub %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1), getRegisterName(inst->rs2));
        fprintf(out, "seqz %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rd));
        break;
    case OP_NE:
        fprintf(out, "sub %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1), getRegisterName(inst->rs2));
        fprintf(out, "snez %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rd));
        break;
    case OP_GT:
        fprintf(out, "slt %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs2), getRegisterName(inst->rs1));
        break;
    case OP_LT:
        fprintf(out, "slt %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1), getRegisterName(inst->rs2));
        break;
    case OP_GE:
        fprintf(out, "slt %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs1), getRegisterName(inst->rs2));
        fprintf(out, "xori %s, %s, 1\n", getRegisterName(inst->rd), getRegisterName(inst->rd));
        break;
    case OP_LE:
        fprintf(out, "slt %s, %s, %s\n", getRegisterName(inst->rd), getRegisterName(inst->rs2), getRegisterName(inst->rs1));
        fprintf(out, "xori %s, %s, 1\n", getRegisterName(inst->rd), getRegisterName(inst->rd));
        break;
    case OP_BP:
        fprintf(out, "ebreak\n");
        break;
    case OP_POP:
        fprintf(out, "lw %s, 0(sp)\n", getRegisterName(inst->rd));
        fprintf(out, "addi sp, sp, 4\n");
        break;
    default:
        break;
    }
}

void printCodeBlock(CodeBlock* codeBlock) {
  Instruction* pc = codeBlock->code;
  int i;
  for (i = 0 ; i < codeBlock->codeSize; i ++) {
    printf("%d:  ",i);
    printAssemblyInstruction(pc, stdout);
    printf("\n");
    pc ++;
  }
}


void loadCode(CodeBlock* codeBlock, FILE* f) {
  Instruction* code = codeBlock->code;
  int n;

  codeBlock->codeSize = 0;
  while (!feof(f)) {
    n = fread(code, sizeof(Instruction), MAX_BLOCK, f);
    code += n;
    codeBlock->codeSize += n;
  }
}


void saveCode(CodeBlock* codeBlock, FILE* f) {
  fwrite(codeBlock->code, sizeof(Instruction), codeBlock->codeSize, f);
}

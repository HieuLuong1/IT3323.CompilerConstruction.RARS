/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */

#include <stdio.h>
#include "reader.h"
#include "codegen.h"  

// RISC-V Register Mapping
// x0  - zero
// x1  - ra
// x2  - sp
// x3  - gp
// x4  - tp
// x5  - t0
// x6  - t1
// x7  - t2
// x8  - s0 
// x9  - s1
// x10 - a0
// x11 - a1
// x12 - a2
// x13 - a3
// x14 - a4
// x15 - a5
// x16 - a6
// x17 - a7
// x18 - s2
// x19 - s3
// x20 - s4
// x21 - s5
// x22 - s6
// x23 - s7
// x24 - s8
// x25 - s9
// x26 - s10
// x27 - s11
// x28 - t3
// x29 - t4
// x30 - t5
// x31 - t6
#define CODE_SIZE 10000
extern SymTab* symtab;

extern Object* readiFunction;
extern Object* readcFunction;
extern Object* writeiProcedure;
extern Object* writecProcedure;
extern Object* writelnProcedure;

int registerUsed[REGISTER_COUNT] = {0};

CodeBlock* codeBlock;

void printUsedRegisters(void) {
    printf("Used registers: ");
    for (int i = 5; i < REGISTER_COUNT; i++) {
        if (i != 8 && registerUsed[i]) {
            printf("%s ", getRegisterName(i));
        }
    }
    printf("\n");
}

// Cấp phát 1 thanh ghi trống 
int allocateRegister(void){
  for(int i = 5; i < REGISTER_COUNT; i++){
    if(i == 8 || i == 31) continue;  // Dành x8 (s0) làm frame pointer, x31(t6) làm chỗ truyền số nguyên lớn
    if(registerUsed[i] == 0){
      registerUsed[i] = 1;
      return i;
    }
  }
  return -1; // Không thể return 0 được do thanh ghi số 0 luôn bằng 0 
}

void freeRegister(int reg){
  if(reg >= 5 && reg < REGISTER_COUNT) registerUsed[reg] = 0;
}

RegisterSaveInfo saveRegisters(int excludeReg) {
    RegisterSaveInfo info;
    info.count = 0;

    for (int i = 5; i < REGISTER_COUNT; i++) {
        if (i == 8 || i == excludeReg) continue;

        if (registerUsed[i]) {
            genINT(4);
            genST(2, i);
            info.registers[info.count++] = i;
        }
    }

    return info;
}

void restoreRegisters(RegisterSaveInfo info) {
    for (int i = info.count - 1; i >= 0; i--) {
        genPOP(info.registers[i]);
    }
}

int computeNestedLevel(Scope* scope) {
  int level = 0;
  Scope* tmp = symtab->currentScope;
  while (tmp != scope) {
    tmp = tmp->outer;
    level ++;
  }
  return level;
}

char* getRegisterName(int reg){
  static char* registerName[REGISTER_COUNT] = {"zero", "ra", "sp", "gp", "tp", "t0", "t1", "t2", "s0", "s1", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "s2", "s3", "s4", "s5", "s6", "s7", "s8", "s9", "s10", "s11", "t3", "t4", "t5", "t6"};
  if(reg < 0 || reg >= REGISTER_COUNT) return NULL;
  return registerName[reg];
}

int genVariableAddress(Object* var) {
  int level = computeNestedLevel(VARIABLE_SCOPE(var));
  int offset = VARIABLE_OFFSET(var);
  int rd = allocateRegister();
  genLA(rd, level, offset);
  return rd;
}

void genVariableValue(Object* var, int rd) {
  int level = computeNestedLevel(VARIABLE_SCOPE(var));
  int offset = VARIABLE_OFFSET(var);
  genLV(rd, level, offset);
}

int genParameterAddress(Object* param) {
  int level = computeNestedLevel(PARAMETER_SCOPE(param));
  int offset = PARAMETER_OFFSET(param);
  int rd = allocateRegister();
  genLA(rd, level, offset);
  return rd;
}

void genParameterValue(Object* param, int rd) {
  int level = computeNestedLevel(PARAMETER_SCOPE(param));
  int offset = PARAMETER_OFFSET(param);
  genLV(rd, level, offset);
}

int genReturnValueAddress(Object* func) {
  int level = computeNestedLevel(FUNCTION_SCOPE(func));
  int offset = RETURN_VALUE_OFFSET;
  int rd = allocateRegister();
  genLA(rd, level, offset);
  return rd;
}

void genReturnValueValue(Object* func) {
  int level = computeNestedLevel(FUNCTION_SCOPE(func));
  int offset = RETURN_VALUE_OFFSET;
  int rd = allocateRegister();
  genLV(rd, level, offset);
}

void genPredefinedProcedureCall(Object* proc, int rd) {
  if (proc == writeiProcedure)
    genWRI(rd);
  else if (proc == writecProcedure)
    genWRC(rd);
  else if (proc == writelnProcedure)
    genWLN();
}

void genProcedureCall(Object* proc) {
  int level = computeNestedLevel(proc->procAttrs->scope->outer);
  genCALL(level, proc->procAttrs->codeAddress);
}

void genPredefinedFunctionCall(Object* func, int rd) {
  if (func == readiFunction)
    genRI(rd);
  else if (func == readcFunction)
    genRC(rd);
}

void genFunctionCall(Object* func, int rd) {
  int level = computeNestedLevel(func->funcAttrs->scope->outer);
  genCALL(level, func->funcAttrs->codeAddress);
  genCV(rd, 10); // Copy return value from a0 to rd
}

void genPOP(int rd) {
    emitPOP(codeBlock, rd);
}

void genLA(int rd, int level, int offset) {
  emitLA(codeBlock, rd, level, offset);
}

Instruction* genLV(int rd, int level, int offset) {
  emitLV(codeBlock, rd, level, offset);
  return &codeBlock->code[codeBlock->codeSize - 1];
}

void genLC(int rd, WORD constant) {
  emitLC(codeBlock, rd, constant);
}

void genLI(int rd, int rs1) {
  emitLI(codeBlock, rd, rs1);
}

Instruction* genINT(int delta) {
  Instruction* inst = codeBlock->code + codeBlock->codeSize;
  emitINT(codeBlock, delta);
  return inst;
}

void genDCT(int delta) {
  emitDCT(codeBlock,delta);
}

Instruction* genJ(CodeAddress label) {
  Instruction* inst = codeBlock->code + codeBlock->codeSize;
  emitJ(codeBlock, label);
  return inst;
}

Instruction* genFJ(CodeAddress label, int rs1) {
  Instruction* inst = codeBlock->code + codeBlock->codeSize;
  emitFJ(codeBlock, rs1, label);
  return inst;
}

void genHL(void) {
  emitHL(codeBlock);
}

void genST(int rs1, int rs2) {
  emitST(codeBlock, rs1, rs2);
}

void genCALL(int level, CodeAddress label) {
  emitCALL(codeBlock, level, label);
}

void genEP(int frameSize) {
  emitEP(codeBlock, frameSize);
}

void genEF(int frameSize) {
  emitEF(codeBlock, frameSize);
}

void genRC(int rd) {
  emitRC(codeBlock, rd);
}

void genRI(int rd) {
  emitRI(codeBlock, rd);
}

void genWRC(int rd) {
  emitWRC(codeBlock, rd);
}

void genWRI(int rd) {
  emitWRI(codeBlock, rd);
}

void genWLN(void) {
  emitWLN(codeBlock);
}

void genAD(int rd, int rs1, int rs2) {
  emitAD(codeBlock, rd, rs1, rs2);
}

void genSB(int rd, int rs1, int rs2) {
  emitSB(codeBlock, rd, rs1, rs2);
}

void genML(int rd, int rs1, int rs2) {
  emitML(codeBlock, rd, rs1, rs2);
}

void genDV(int rd, int rs1, int rs2) {
  emitDV(codeBlock, rd, rs1, rs2);
}

void genNEG(int rd, int rs1) {
  emitNEG(codeBlock, rd, rs1);
}

void genCV(int rd, int rs1) {
  emitCV(codeBlock, rd, rs1);
}

void genEQ(int rd, int rs1, int rs2) {
  emitEQ(codeBlock, rd, rs1, rs2);
}

void genNE(int rd, int rs1, int rs2) {
  emitNE(codeBlock, rd, rs1, rs2);
}

void genGT(int rd, int rs1, int rs2) {
  emitGT(codeBlock, rd, rs1, rs2);
}

void genGE(int rd, int rs1, int rs2) {
  emitGE(codeBlock, rd, rs1, rs2);
}

void genLT(int rd, int rs1, int rs2) {
  emitLT(codeBlock, rd, rs1, rs2);
}

void genLE(int rd, int rs1, int rs2) {
  emitLE(codeBlock, rd, rs1, rs2);
}

void updateJ(Instruction* jmp, CodeAddress label) {
  jmp->label = label;
}

void updateFJ(Instruction* jmp, CodeAddress label) {
  jmp->label = label;
}

CodeAddress getCurrentCodeAddress(void) {
  return codeBlock->codeSize;
}

int isPredefinedFunction(Object* func) {
  return ((func == readiFunction) || (func == readcFunction));
}

int isPredefinedProcedure(Object* proc) {
  return ((proc == writeiProcedure) || (proc == writecProcedure) || (proc == writelnProcedure));
}

void initCodeBuffer(void) {
  codeBlock = createCodeBlock(CODE_SIZE);
}

void printCodeBuffer(void) {
  printCodeBlock(codeBlock);
}

void cleanCodeBuffer(void) {
  freeCodeBlock(codeBlock);
}

int isLabelTarget(Instruction* targetInst){
  CodeAddress targetAddress = targetInst - codeBlock->code;

  for(int i = 0; i < codeBlock->codeSize; i++){
    Instruction* sourceInst = &codeBlock->code[i];
    switch(sourceInst->op){
      case OP_CALL:
      case OP_J:
      case OP_FJ:
        if(sourceInst->label == targetAddress) return 1;
        break;
      default:
        break;
    }
  }
  return 0;
}

int serialize(char* fileName) {
  FILE* f;

  f = fopen(fileName, "w");
  if (f == NULL) return IO_ERROR;

  fprintf(f, ".text\n");
  fprintf(f, ".globl _start\n");
  fprintf(f, "_start:\n");
  fprintf(f, "    li sp, 0x7fffeffc\n");
  fprintf(f, "    mv s0, sp\n");

  for (int i = 0; i < codeBlock->codeSize; i++) {
    if (isLabelTarget(&codeBlock->code[i]))
      fprintf(f, "L%d:\n", i);
    printAssemblyInstruction(&codeBlock->code[i], f);
  }

  fclose(f);
  return IO_SUCCESS;
}

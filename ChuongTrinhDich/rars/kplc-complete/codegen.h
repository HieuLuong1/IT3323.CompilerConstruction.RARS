/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */

#ifndef __CODEGEN_H__
#define __CODEGEN_H__

#include "symtab.h"
#include "instructions.h"

#define RESERVED_WORDS 16

#define PROCEDURE_PARAM_COUNT(proc) (proc->procAttrs->numOfParams)
#define PROCEDURE_SCOPE(proc) (proc->procAttrs->scope)
#define PROCEDURE_FRAME_SIZE(proc) (proc->procAttrs->scope->frameSize)

#define FUNCTION_PARAM_COUNT(func) (func->funcAttrs->numOfParams)
#define FUNCTION_SCOPE(func) (func->funcAttrs->scope)
#define FUNCTION_FRAME_SIZE(func) (func->funcAttrs->scope->frameSize)

#define PROGRAM_SCOPE(prog) (prog->progAttrs->scope)
#define PROGRAM_FRAME_SIZE(prog) (prog->progAttrs->scope->frameSize)

#define VARIABLE_OFFSET(var) (var->varAttrs->localOffset)
#define VARIABLE_SCOPE(var) (var->varAttrs->scope)

#define PARAMETER_OFFSET(param) (param->paramAttrs->localOffset)
#define PARAMETER_SCOPE(param) (param->paramAttrs->scope)

#define RETURN_VALUE_OFFSET 0
#define DYNAMIC_LINK_OFFSET 4
#define RETURN_ADDRESS_OFFSET 8
#define STATIC_LINK_OFFSET 12
#define REGISTER_COUNT 32 
typedef struct {
    int registers[REGISTER_COUNT];
    int count;
} RegisterSaveInfo;

void printUsedRegisters(void);

RegisterSaveInfo saveRegisters(int excludeReg);
void restoreRegisters(RegisterSaveInfo info);
int computeNestedLevel(Scope* scope); // OK

int genVariableAddress(Object* var); // OK
void genVariableValue(Object* var, int rd); // OK

int genParameterAddress(Object* param); // OK
void genParameterValue(Object* param, int rd); // OK 

int genReturnValueAddress(Object* func); // OK
void genReturnValueValue(Object* func); // OK 

void genPredefinedProcedureCall(Object* proc, int rd); // OK
void genProcedureCall(Object* proc); // OK

void genPredefinedFunctionCall(Object* func, int rd); // OK
void genFunctionCall(Object* func, int rd); // OK

void genPOP(int rd);
void genLA(int rd, int level, int offset); // OK
Instruction* genLV(int rd, int level, int offset); // OK
void genLC(int rd, WORD constant); // OK
void genLI(int rd, int rs1); // OK
Instruction* genINT(int delta); // OK
void genDCT(int delta); // OK
Instruction* genJ(CodeAddress label); // OK
Instruction* genFJ(CodeAddress label, int rs1); // OK
void genHL(void); // OK
void genST(int rs1, int rs2); // OK
void genCALL(int level, CodeAddress label); // OK
void genEP(int frameSize); // OK
void genEF(int frameSize); // OK
void genRC(int rd); // OK
void genRI(int rd); // OK
void genWRC(int rd); // OK
void genWRI(int rd); // OK
void genWLN(void); // OK
void genAD(int rd, int rs1, int rs2); // OK
void genSB(int rd, int rs1, int rs2); // OK
void genML(int rd, int rs1, int rs2); // OK
void genDV(int rd, int rs1, int rs2); // OK
void genNEG(int rd, int rs1); // OK
void genCV(int rd, int rs1); // OK
void genEQ(int rd, int rs1, int rs2); // OK
void genNE(int rd, int rs1, int rs2); // OK
void genGT(int rd, int rs1, int rs2); // OK
void genGE(int rd, int rs1, int rs2); // OK
void genLT(int rd, int rs1, int rs2); // OK
void genLE(int rd, int rs1, int rs2); // OK

void updateJ(Instruction* jmp, CodeAddress label); // OK
void updateFJ(Instruction* jmp, CodeAddress label); // OK

CodeAddress getCurrentCodeAddress(void);
int allocateRegister(void);
void freeRegister(int reg);
int isLabelTarget(Instruction* inst);
int isPredefinedProcedure(Object* proc);
int isPredefinedFunction(Object* func);
char* getRegisterName(int reg);

void initCodeBuffer(void);
void printCodeBuffer(void);
void cleanCodeBuffer(void);

int serialize(char* fileName);

#endif 

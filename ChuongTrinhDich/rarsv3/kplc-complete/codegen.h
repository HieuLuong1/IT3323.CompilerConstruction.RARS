#ifndef __CODEGEN_H__
#define __CODEGEN_H__

#include "symtab.h"
#include "instructions.h"

#define PROCEDURE_PARAM_COUNT(proc) (proc->procAttrs->paramCount)
#define PROCEDURE_SCOPE(proc) (proc->procAttrs->scope)
#define PROCEDURE_FRAME_SIZE(proc) (proc->procAttrs->scope->frameSize)

#define FUNCTION_PARAM_COUNT(func) (func->funcAttrs->paramCount)
#define FUNCTION_SCOPE(func) (func->funcAttrs->scope)
#define FUNCTION_FRAME_SIZE(func) (func->funcAttrs->scope->frameSize)

#define PROGRAM_SCOPE(prog) (prog->progAttrs->scope)
#define PROGRAM_FRAME_SIZE(prog) (prog->progAttrs->scope->frameSize)

#define VARIABLE_OFFSET(var) (var->varAttrs->localOffset)
#define VARIABLE_SCOPE(var) (var->varAttrs->scope)

#define PARAMETER_OFFSET(param) (param->paramAttrs->localOffset)
#define PARAMETER_SCOPE(param) (param->paramAttrs->scope)

int computeNestedLevel(Scope* scope);

void genPredefinedProcedureCall(Object* proc);
void genProcedureCall(Object* proc);
void genPredefinedFunctionCall(Object* func);
void genFunctionCall(Object* func);

int isPredefinedProcedure(Object* proc);
int isPredefinedFunction(Object* func);

void initCodeGenerator(void);
void cleanCodeGenerator(void);
int saveAssembly(char* fileName);

/* Code sections */
void beginMainProgram(char* programName);
void beginProcedure(Object* proc);
void endProcedure(void);

/* Global data */
void addGlobalVariable(char* name, int size);

/* Register management */
void pushRegister(void);
void popRegister(void);
Register getTopRegister(void);

/* Labels and control flow */
int createLabel(void);
void placeLabel(int label);
void genJump(int label);

void genBranchRegisters(OpCode op, Register lhs, Register rhs, int label);
void genPushStack(Register reg);
void genPopStack(Register reg);
void genLoadStack(Register reg, int offset);

void genLoadMemory(Register dest, Register base, int offset);
void genStoreMemory(Register src, Register base, int offset);
void genAddImmediate(Register dest, Register src, int immediate);

/* Variable access */
void genLoadVariable(Object* var);
void genStoreVariable(Object* var);

void genReturnFromSubroutine(void);
void genMove(Register dest, Register src);
void genLoadConstant(int value);
void genAdd(void);
void genSub(void);
void genMul(void);
void genDiv(void);
void genNeg(void);

void genVariableAddress(Object* var);
void genParameterAddress(Object* param);
void genParameterValue(Object* param);

void genLoadIndirect(void);
void genStoreIndirect(void);
void genFunctionReturnAddress(Object* func);
void genLoadFunctionReturnValue(Object* func);

void genBranchFalse(OpCode op, int label);

void genExitProgram(void);

void genMoveTopToArgumentRegisters(int argCount);
void genParameterLValueAddress(Object* param);

#endif
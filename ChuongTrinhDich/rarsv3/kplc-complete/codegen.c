/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "reader.h"
#include "codegen.h" 
#include "instructions.h" 

#define MAX_PROCEDURES 100
#define MAX_SECTION_DEPTH 100
static int frameSizeStack[MAX_SECTION_DEPTH];
static int frameTop = -1;

static int align16(int size) {
    return (size + 15) & ~15;
}

extern SymTab* symtab;

extern Object* readiFunction;
extern Object* readcFunction;
extern Object* writeiProcedure;
extern Object* writecProcedure;
extern Object* writelnProcedure;

typedef struct {
    char* data;
    int length;
    int capacity;
} AssemblyBuffer;

static AssemblyBuffer dataSection;
static CodeBlock* mainSection;
static CodeBlock* currentSection;

static CodeBlock* procedureBlocks[MAX_PROCEDURES];
static int procedureCount = 0;

static CodeBlock* sectionStack[MAX_SECTION_DEPTH];
static int sectionTop = -1;

static void initBuffer(AssemblyBuffer* buffer) {
    buffer->data = NULL;
    buffer->length = 0;
    buffer->capacity = 0;
}

static void cleanBuffer(AssemblyBuffer* buffer) {
    free(buffer->data);
    buffer->data = NULL;
    buffer->length = 0;
    buffer->capacity = 0;
}

static void appendData(const char* format, ...) {
    va_list args;
    char temp[256];

    va_start(args, format);
    vsnprintf(temp, sizeof(temp), format, args);
    va_end(args);

    int len = strlen(temp);
    int required = dataSection.length + len + 1;

    if (required > dataSection.capacity) {
        int newCapacity = dataSection.capacity == 0 ? 256 : dataSection.capacity;

        while (newCapacity < required)
            newCapacity *= 2;

        dataSection.data = realloc(dataSection.data, newCapacity);
        dataSection.capacity = newCapacity;
    }

    memcpy(dataSection.data + dataSection.length, temp, len + 1);
    dataSection.length += len;
}

void addGlobalVariable(char* name, int size) {
    appendData("%s: .space %d\n", name, size);
}

#define REGISTER_COUNT 18
#define CALLEE_SAVED_COUNT 11

static Register temporaryRegisters[REGISTER_COUNT] = {
    R_T0, R_T1, R_T2, R_T3, R_T4, R_T5, R_T6,
    R_S1, R_S2, R_S3, R_S4, R_S5, R_S6,
    R_S7, R_S8, R_S9, R_S10, R_S11
};

static int registerTop = -1;

static int procedureLabelCount = 0;
static int jumpLabelCount = 0;

void pushRegister(void) {
    if (registerTop + 1 >= REGISTER_COUNT) {
        fprintf(stderr, "Register stack overflow\n");
        exit(1);
    }
    registerTop++;
}

void popRegister(void) {
    if (registerTop < 0) {
        fprintf(stderr, "Register stack underflow\n");
        exit(1);
    }
    registerTop--;
}

Register getTopRegister(void) {
    if (registerTop < 0) return R_NONE;
    return temporaryRegisters[registerTop];
}

void beginMainProgram(char* programName) {
    (void)programName;
    currentSection = mainSection;
    emitLabel(currentSection, "main");
}
#define STATIC_LINK_OFFSET(scope) ((scope)->frameSize + 4)

/* Tìm địa chỉ frame của một scope tổ tiên */
static void genFrameAddress(Scope* targetScope, Register dest) {
    Scope* currentScope = symtab->currentScope;
    Scope* programScope = symtab->program->progAttrs->scope;

    if (targetScope == programScope) {
        fprintf(stderr, "Codegen error: Program scope has no stack frame\n");
        exit(1);
    }

    emitMv(currentSection, dest, R_FP);

    while (currentScope != targetScope) {
        if (currentScope == NULL || currentScope == programScope) {
            fprintf(stderr, "Codegen error: target scope is not an ancestor\n");
            exit(1);
        }

        emitLW(currentSection, dest,
               STATIC_LINK_OFFSET(currentScope), dest);

        currentScope = currentScope->outer;
    }
}

/* Tính static link cần truyền cho function/procedure được gọi */
static void genStaticLink(Object* proc) {
    Scope* targetScope;

    if (proc->kind == OBJ_FUNCTION)
        targetScope = proc->funcAttrs->scope->outer;
    else
        targetScope = proc->procAttrs->scope->outer;

    Scope* programScope = symtab->program->progAttrs->scope;

    if (targetScope == programScope) {
        emitLi(currentSection, R_T6, 0);
        return;
    }

    genFrameAddress(targetScope, R_T6);
}
void beginProcedure(Object* proc) {
    sectionStack[++sectionTop] = currentSection;

    currentSection = createCodeBlock(1000);
    emitLabel(currentSection, proc->name);

    int frameSize;

    if (proc->kind == OBJ_FUNCTION)
        frameSize = FUNCTION_FRAME_SIZE(proc);
    else
        frameSize = PROCEDURE_FRAME_SIZE(proc);

    frameSizeStack[++frameTop] = frameSize;
    printf("DEBUG: procedure=%s, frameSize=%d\n", proc->name, frameSize);
    printf("DEBUG: raOffset=%d, fpOffset=%d, totalSize=%d\n",
       frameSize + 4, frameSize + 8, align16(frameSize + 12));

    int raOffset = frameSize + 8;
    int fpOffset = frameSize + 12;
    int totalSize = align16(frameSize + 16);

    // Allocate stack frame
    emitI(currentSection, RV_ADDI, R_SP, R_SP, -totalSize);

    // Save return address and old frame pointer
    emitSW(currentSection, R_RA, raOffset, R_SP);
    emitSW(currentSection, R_FP, fpOffset, R_SP);

    // Set frame pointer
    emitMv(currentSection, R_FP, R_SP);
    emitSW(currentSection, R_T6, frameSize + 4, R_FP);

    // Copy parameters from argument registers to stack frame
    int paramCount;

    if (proc->kind == OBJ_FUNCTION)
        paramCount = FUNCTION_PARAM_COUNT(proc);
    else
        paramCount = PROCEDURE_PARAM_COUNT(proc);

    Register argRegs[] = {
        R_A0, R_A1, R_A2, R_A3,
        R_A4, R_A5, R_A6, R_A7
    };

    for (int i = 0; i < paramCount && i < 8; i++) {
        emitSW(currentSection, argRegs[i], i * 4, R_FP);
    }
}

void endProcedure(void) {
    if (sectionTop < 0 || procedureCount >= MAX_PROCEDURES) {
        fprintf(stderr, "Invalid procedure section state\n");
        exit(1);
    }
    procedureBlocks[procedureCount++] = currentSection;
    currentSection = sectionStack[sectionTop--];
    frameTop--;
}

int createLabel(void) {
    return ++jumpLabelCount;
}

void placeLabel(int label) {
    char name[MAX_SYM_LEN + 1];
    snprintf(name, sizeof(name), "L%d", label);
    emitLabel(currentSection, name);
}

void genJump(int label) {
    char name[MAX_SYM_LEN + 1];
    snprintf(name, sizeof(name), "L%d", label);
    emitJ(currentSection, name);
}

void genExitProgram(void){
    emitLi(currentSection, R_A7, 10);
    emitEcall(currentSection);
}

void genReturnFromSubroutine(void) {
    if (frameTop < 0) {
        fprintf(stderr, "Codegen error: no active stack frame\n");
        exit(1);
    }

    int frameSize = frameSizeStack[frameTop];

    int raOffset = frameSize + 8;
    int fpOffset = frameSize + 12;
    int totalSize = align16(frameSize + 16);

    // Restore return address and old frame pointer
    emitLW(currentSection, R_RA, raOffset, R_FP);
    emitLW(currentSection, R_T0, fpOffset, R_FP);

    // Release stack frame
    emitI(currentSection, RV_ADDI, R_SP, R_SP, totalSize);

    // Restore frame pointer and return
    emitMv(currentSection, R_FP, R_T0);
    emitRet(currentSection);
}

void initCodeGenerator(void) {
    int i;

    initBuffer(&dataSection);

    mainSection = createCodeBlock(1000);
    if (mainSection == NULL) {
        fprintf(stderr, "Cannot create main code block\n");
        exit(1);
    }

    currentSection = mainSection;

    procedureCount = 0;
    frameTop = -1;
    sectionTop = -1;
    registerTop = -1;
    procedureLabelCount = 0;
    jumpLabelCount = 0;

    for (i = 0; i < MAX_PROCEDURES; i++)
        procedureBlocks[i] = NULL;

    for (i = 0; i < MAX_SECTION_DEPTH; i++)
        sectionStack[i] = NULL;
}

void cleanCodeGenerator(void) {
    int i;

    cleanBuffer(&dataSection);

    freeCodeBlock(mainSection);
    mainSection = NULL;

    for (i = 0; i < procedureCount; i++) {
        freeCodeBlock(procedureBlocks[i]);
        procedureBlocks[i] = NULL;
    }

    currentSection = NULL;
    procedureCount = 0;
    sectionTop = -1;
    registerTop = -1;
}

int saveAssembly(char* fileName) {
    FILE* file;
    int i;

    file = fopen(fileName, "w");
    if (file == NULL) {
        perror("Cannot open assembly file");
        return FALSE;
    }

    fprintf(file, ".data\n");
    if (dataSection.data != NULL)
        fprintf(file, "%s", dataSection.data);

    fprintf(file, "\n.text\n.globl main\n");

    saveCode(mainSection, file);

    for (i = 0; i < procedureCount; i++)
        saveCode(procedureBlocks[i], file);

    fclose(file);
    return TRUE;
}

void genProcedureCall(Object* proc) {
    if (proc == writeiProcedure) {
        emitLi(currentSection, R_A7, 1);
        emitEcall(currentSection);
    }
    else if (proc == writecProcedure) {
        emitLi(currentSection, R_A7, 11);
        emitEcall(currentSection);
    }
    else if (proc == writelnProcedure) {
        emitLi(currentSection, R_A0, 10);
        emitLi(currentSection, R_A7, 11);
        emitEcall(currentSection);
    }
    else {
        int savedCount = registerTop + 1;

        for (int i = 0; i < savedCount; i++) {
            genPushStack(temporaryRegisters[i]);
        }

        /* Truyền địa chỉ frame cha qua T6 */
        genStaticLink(proc);

        emitJal(currentSection, R_RA, proc->name);

        for (int i = savedCount - 1; i >= 0; i--) {
            genPopStack(temporaryRegisters[i]);
        }
    }
}

void genMove(Register dest, Register src) {
    emitMv(currentSection, dest, src);
}

void genLoadConstant(int value) {
    pushRegister();
    emitLi(currentSection, getTopRegister(), value);
}

void genAdd(void) {
    Register rhs = getTopRegister();
    popRegister();
    Register lhs = getTopRegister();
    emitR(currentSection, RV_ADD, lhs, lhs, rhs);
}

void genSub(void) {
    Register rhs = getTopRegister();
    popRegister();
    Register lhs = getTopRegister();
    emitR(currentSection, RV_SUB, lhs, lhs, rhs);
}

void genMul(void) {
    Register rhs = getTopRegister();
    popRegister();
    Register lhs = getTopRegister();
    emitR(currentSection, RV_MUL, lhs, lhs, rhs);
}

void genDiv(void) {
    Register rhs = getTopRegister();
    popRegister();
    Register lhs = getTopRegister();
    emitR(currentSection, RV_DIV, lhs, lhs, rhs);
}

void genNeg(void) {
    Register reg = getTopRegister();
    emitNeg(currentSection, reg, reg);
}

static int isGlobalVariable(Object* var) {
    return var->varAttrs->scope == symtab->program->progAttrs->scope;
}

void genVariableAddress(Object* var) {
    pushRegister();
    Register reg = getTopRegister();

    if (isGlobalVariable(var)) {
        emitLa(currentSection, reg, var->name);
    } else {
        genFrameAddress(var->varAttrs->scope, reg);
        emitI(currentSection, RV_ADDI, reg, reg,
              VARIABLE_OFFSET(var));
    }
}

void genLoadVariable(Object* var) {
    pushRegister();
    Register reg = getTopRegister();

    if (isGlobalVariable(var)) {
        emitLa(currentSection, reg, var->name);
        emitLW(currentSection, reg, 0, reg);
    } 
    else if (var->varAttrs->scope == symtab->currentScope) {
        emitLW(currentSection, reg, VARIABLE_OFFSET(var), R_FP);
    } 
    else {
        genFrameAddress(var->varAttrs->scope, reg);
        emitLW(currentSection, reg, VARIABLE_OFFSET(var), reg);
    }
}

void genStoreVariable(Object* var) {
    Register value = getTopRegister();

    if (isGlobalVariable(var)) {
        pushRegister();
        Register address = getTopRegister();

        emitLa(currentSection, address, var->name);
        emitSW(currentSection, value, 0, address);

        popRegister();
    }
    else if (var->varAttrs->scope == symtab->currentScope) {
        emitSW(currentSection, value,
               VARIABLE_OFFSET(var), R_FP);
    }
    else {
        pushRegister();
        Register address = getTopRegister();

        genFrameAddress(var->varAttrs->scope, address);
        emitI(currentSection, RV_ADDI, address, address,
              VARIABLE_OFFSET(var));
        emitSW(currentSection, value, 0, address);

        popRegister();
    }

    popRegister();
}

void genParameterAddress(Object* param) {
    pushRegister();
    Register reg = getTopRegister();

    genFrameAddress(param->paramAttrs->scope, reg);
    emitI(currentSection, RV_ADDI, reg, reg,
          PARAMETER_OFFSET(param));
}

void genParameterValue(Object* param) {
    pushRegister();
    Register reg = getTopRegister();

    if (param->paramAttrs->scope == symtab->currentScope) {
        emitLW(currentSection, reg, PARAMETER_OFFSET(param), R_FP);
    } else {
        genFrameAddress(param->paramAttrs->scope, reg);
        emitI(currentSection, RV_ADDI, reg, reg,
              PARAMETER_OFFSET(param));
        emitLW(currentSection, reg, 0, reg);
    }
}

void genLoadIndirect(void) {
    Register address = getTopRegister();
    emitLW(currentSection, address, 0, address);
}

void genStoreIndirect(void) {
    Register value = getTopRegister();
    popRegister();
    Register address = getTopRegister();
    emitSW(currentSection, value, 0, address);
    popRegister();
}

void genFunctionReturnAddress(Object* func) {
    pushRegister();
    Register reg = getTopRegister();

    genFrameAddress(func->funcAttrs->scope, reg);

    emitI(currentSection, RV_ADDI, reg, reg,
          FUNCTION_FRAME_SIZE(func));
}

void genLoadFunctionReturnValue(Object* func) {
    genFrameAddress(func->funcAttrs->scope, R_T0);

    emitI(currentSection, RV_ADDI, R_T0, R_T0,
          FUNCTION_FRAME_SIZE(func));

    emitLW(currentSection, R_A0, 0, R_T0);
}

int isPredefinedProcedure(Object* proc) {
    return proc == writeiProcedure || proc == writecProcedure || proc == writelnProcedure;
}

int isPredefinedFunction(Object* func) {
    return func == readiFunction || func == readcFunction;
}


void genFunctionCall(Object* func) {
    // Trường hợp gọi hàm dựng sẵn: readi(), readc()
    if (func == readiFunction) {
        emitLi(currentSection, R_A7, 5);
        emitEcall(currentSection);

        pushRegister();
        emitMv(currentSection, getTopRegister(), R_A0);
        return;
    }

    if (func == readcFunction) {
        emitLi(currentSection, R_A7, 12);
        emitEcall(currentSection);

        pushRegister();
        emitMv(currentSection, getTopRegister(), R_A0);
        return;
    }

    int savedCount = registerTop + 1;

    for (int i = 0; i < savedCount; i++) {
        genPushStack(temporaryRegisters[i]);
    }

    genStaticLink(func);

    emitJal(currentSection, R_RA, func->name);

    /* Lưu kết quả trả về */
    pushRegister();
    emitMv(currentSection, getTopRegister(), R_A0);

    for (int i = savedCount - 1; i >= 0; i--) {
        genPopStack(temporaryRegisters[i]);
    }
}


void genPredefinedProcedureCall(Object* proc) {
    genProcedureCall(proc);
}

void genPredefinedFunctionCall(Object* func) {
    genFunctionCall(func);
}

void genBranchFalse(OpCode op, int label) {
    Register rhs = getTopRegister();
    popRegister();

    Register lhs = getTopRegister();
    popRegister();

    char name[MAX_SYM_LEN + 1];
    snprintf(name, sizeof(name), "L%d", label);

    OpCode inverse;

    switch (op) {
    case RV_BEQ: inverse = RV_BNE; break;
    case RV_BNE: inverse = RV_BEQ; break;
    case RV_BLT: inverse = RV_BGE; break;
    case RV_BGE: inverse = RV_BLT; break;
    case RV_BGT: inverse = RV_BLE; break;
    case RV_BLE: inverse = RV_BGT; break;
    default:
        fprintf(stderr, "Invalid branch opcode\n");
        exit(1);
    }

    emitBranch(currentSection, inverse, lhs, rhs, name);
}

void genBranchRegisters(OpCode op, Register lhs, Register rhs, int label) {
    char name[MAX_SYM_LEN + 1];
    snprintf(name, sizeof(name), "L%d", label);
    emitBranch(currentSection, op, lhs, rhs, name);
}

void genPushStack(Register reg) {
    emitI(currentSection, RV_ADDI, R_SP, R_SP, -4);
    emitSW(currentSection, reg, 0, R_SP);
}

void genPopStack(Register reg) {
    emitLW(currentSection, reg, 0, R_SP);
    emitI(currentSection, RV_ADDI, R_SP, R_SP, 4);
}

void genLoadStack(Register reg, int offset) {
    emitLW(currentSection, reg, offset, R_SP);
}

void genLoadMemory(Register dest, Register base, int offset) {
    emitLW(currentSection, dest, offset, base);
}

void genStoreMemory(Register src, Register base, int offset) {
    emitSW(currentSection, src, offset, base);
}

void genAddImmediate(Register dest, Register src, int immediate) {
    emitI(currentSection, RV_ADDI, dest, src, immediate);
}

void genMoveTopToArgumentRegisters(int argCount) {
    int firstRegister = registerTop - argCount + 1;

    for (int i = 0; i < argCount; i++) {
        emitMv(currentSection, R_A0 + i,
               temporaryRegisters[firstRegister + i]);
    }

    for (int i = 0; i < argCount; i++) {
        popRegister();
    }
}

void genParameterLValueAddress(Object* param) {
    pushRegister();
    Register reg = getTopRegister();

    genFrameAddress(param->paramAttrs->scope, reg);
    emitI(currentSection, RV_ADDI, reg, reg,
          PARAMETER_OFFSET(param));

    if (param->paramAttrs->kind == PARAM_REFERENCE)
        emitLW(currentSection, reg, 0, reg);
}

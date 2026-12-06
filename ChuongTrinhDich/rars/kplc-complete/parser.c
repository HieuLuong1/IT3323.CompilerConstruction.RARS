/* 
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */
#include <stdio.h>
#include <stdlib.h>

#include "reader.h"
#include "scanner.h"
#include "parser.h"
#include "semantics.h"
#include "error.h"
#include "debug.h"
#include "codegen.h"

#define ASSIGN_BUFFER_OFFSET 0

Token *currentToken;
Token *lookAhead;

extern Type* intType;
extern Type* charType;
extern SymTab* symtab;

void scan(void) {
  Token* tmp = currentToken;
  currentToken = lookAhead;
  lookAhead = getValidToken();
  free(tmp);
}

void eat(TokenType tokenType) {
  if (lookAhead->tokenType == tokenType) {
    //    printToken(lookAhead);
    scan();
  } else missingToken(tokenType, lookAhead->lineNo, lookAhead->colNo);
}

void compileProgram(void) {
  Object* program;

  eat(KW_PROGRAM);
  eat(TK_IDENT);

  program = createProgramObject(currentToken->string);
  program->progAttrs->codeAddress = getCurrentCodeAddress();
  enterBlock(program->progAttrs->scope);

  eat(SB_SEMICOLON);

  compileBlock();
  eat(SB_PERIOD);

  genHL();

  exitBlock();
}

void compileConstDecls(void) {
  Object* constObj;
  ConstantValue* constValue;

  if (lookAhead->tokenType == KW_CONST) {
    eat(KW_CONST);
    do {
      eat(TK_IDENT);
      checkFreshIdent(currentToken->string);
      constObj = createConstantObject(currentToken->string);
      declareObject(constObj);
      
      eat(SB_EQ);
      constValue = compileConstant();
      constObj->constAttrs->value = constValue;
      
      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  }
}

void compileTypeDecls(void) {
  Object* typeObj;
  Type* actualType;

  if (lookAhead->tokenType == KW_TYPE) {
    eat(KW_TYPE);
    do {
      eat(TK_IDENT);
      
      checkFreshIdent(currentToken->string);
      typeObj = createTypeObject(currentToken->string);
      declareObject(typeObj);
      
      eat(SB_EQ);
      actualType = compileType();
      typeObj->typeAttrs->actualType = actualType;
      
      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  } 
}

void compileVarDecls(void) {
  Object* varObj;
  Type* varType;

  if (lookAhead->tokenType == KW_VAR) {
    eat(KW_VAR);
    do {
      eat(TK_IDENT);
      checkFreshIdent(currentToken->string);
      varObj = createVariableObject(currentToken->string);
      eat(SB_COLON);
      varType = compileType();
      varObj->varAttrs->type = varType;
      declareObject(varObj);      
      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  } 
}

ObjectNode* getCurrentParamList(void) {
  Object* owner = symtab->currentScope->owner;

  if (owner->kind == OBJ_FUNCTION)
    return owner->funcAttrs->paramList;

  if (owner->kind == OBJ_PROCEDURE)
    return owner->procAttrs->paramList;

  return NULL;
}

void compileBlock(void) {
  ObjectNode* paramList;
  ObjectNode* node;
  Instruction** loadInstructions = NULL;
  int paramCount = 0;
  int frameSize;
  Instruction* jmp;
  
  jmp = genJ(DC_VALUE);

  compileConstDecls();
  compileTypeDecls();
  compileVarDecls();
  compileSubDecls();

  updateJ(jmp,getCurrentCodeAddress());
  Instruction* intInstruction = genINT(symtab->currentScope->frameSize);
  genCV(8, 2); // mv s0, sp
  Instruction* dynamicLinkLoad = NULL;
  Instruction* staticLinkLoad = NULL;
  Object* owner = symtab->currentScope->owner;
  if (owner->kind == OBJ_FUNCTION || owner->kind == OBJ_PROCEDURE) {
    int valueReg = allocateRegister();
    int addrReg = allocateRegister();

    // Dynamic link
    dynamicLinkLoad = genLV(valueReg, 0, 0);
    genLA(addrReg, 0, DYNAMIC_LINK_OFFSET);
    genST(addrReg, valueReg);

    // Static link
    staticLinkLoad = genLV(valueReg, 0, 0);
    genLA(addrReg, 0, STATIC_LINK_OFFSET);
    genST(addrReg, valueReg);

    freeRegister(valueReg);
    freeRegister(addrReg);
  }
  paramList = getCurrentParamList();
  for(node = paramList; node != NULL; node = node->next) {
    Object* param = node->object;
    int valueReg = allocateRegister();
    int addrReg = allocateRegister();
    loadInstructions = realloc(loadInstructions, sizeof(Instruction*) * (paramCount + 1));
    loadInstructions[paramCount] = genLV(valueReg, 0, 0);
    genLA(addrReg, 0, param->paramAttrs->localOffset);
    genST(addrReg, valueReg);
    freeRegister(valueReg);
    freeRegister(addrReg);
    paramCount++;
  }

  eat(KW_BEGIN);
  compileStatements();
  eat(KW_END);
  frameSize = symtab->currentScope->frameSize + symtab->currentScope->tempSize;
  if (dynamicLinkLoad != NULL) {
    dynamicLinkLoad->immediate = frameSize + 4;
    staticLinkLoad->immediate = frameSize + 8;
  }

  for (int i = 0; i < paramCount; i++) {
    loadInstructions[i]->immediate = frameSize + 12 + 4 * (paramCount - 1 - i);
  }

  intInstruction->immediate = frameSize;
  free(loadInstructions);
}

void compileSubDecls(void) {
  while ((lookAhead->tokenType == KW_FUNCTION) || (lookAhead->tokenType == KW_PROCEDURE)) {
    if (lookAhead->tokenType == KW_FUNCTION)
      compileFuncDecl();
    else compileProcDecl();
  }
}

void compileFuncDecl(void) {
  Object* funcObj;
  Type* returnType;

  eat(KW_FUNCTION);
  eat(TK_IDENT);

  checkFreshIdent(currentToken->string);
  funcObj = createFunctionObject(currentToken->string);
  funcObj->funcAttrs->codeAddress = getCurrentCodeAddress();
  declareObject(funcObj);

  enterBlock(funcObj->funcAttrs->scope);
  
  compileParams();

  eat(SB_COLON);
  returnType = compileBasicType();
  funcObj->funcAttrs->returnType = returnType;

  eat(SB_SEMICOLON);

  compileBlock();

  genEF(symtab->currentScope->frameSize + symtab->currentScope->tempSize);
  eat(SB_SEMICOLON);

  exitBlock();
}

void compileProcDecl(void) {
  Object* procObj;

  eat(KW_PROCEDURE);
  eat(TK_IDENT);

  checkFreshIdent(currentToken->string);
  procObj = createProcedureObject(currentToken->string);
  procObj->procAttrs->codeAddress = getCurrentCodeAddress();
  declareObject(procObj);

  enterBlock(procObj->procAttrs->scope);

  compileParams();

  eat(SB_SEMICOLON);
  compileBlock();

  genEP(symtab->currentScope->frameSize + symtab->currentScope->tempSize);
  eat(SB_SEMICOLON);

  exitBlock();
}

ConstantValue* compileUnsignedConstant(void) {
  ConstantValue* constValue = NULL;
  Object* obj;

  switch (lookAhead->tokenType) {
  case TK_NUMBER:
    eat(TK_NUMBER);
    constValue = makeIntConstant(currentToken->value);
    break;
  case TK_IDENT:
    eat(TK_IDENT);

    obj = checkDeclaredConstant(currentToken->string);
    constValue = duplicateConstantValue(obj->constAttrs->value);

    break;
  case TK_CHAR:
    eat(TK_CHAR);
    constValue = makeCharConstant(currentToken->string[0]);
    break;
  default:
    error(ERR_INVALID_CONSTANT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return constValue;
}

ConstantValue* compileConstant(void) {
  ConstantValue* constValue;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    constValue = compileConstant2();
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    constValue = compileConstant2();
    constValue->intValue = - constValue->intValue;
    break;
  case TK_CHAR:
    eat(TK_CHAR);
    constValue = makeCharConstant(currentToken->string[0]);
    break;
  default:
    constValue = compileConstant2();
    break;
  }
  return constValue;
}

ConstantValue* compileConstant2(void) {
  ConstantValue* constValue = NULL;
  Object* obj;

  switch (lookAhead->tokenType) {
  case TK_NUMBER:
    eat(TK_NUMBER);
    constValue = makeIntConstant(currentToken->value);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredConstant(currentToken->string);
    if (obj->constAttrs->value->type == TP_INT)
      constValue = duplicateConstantValue(obj->constAttrs->value);
    else
      error(ERR_UNDECLARED_INT_CONSTANT,currentToken->lineNo, currentToken->colNo);
    break;
  default:
    error(ERR_INVALID_CONSTANT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return constValue;
}

Type* compileType(void) {
  Type* type = NULL;
  Type* elementType;
  int arraySize;
  Object* obj;

  switch (lookAhead->tokenType) {
  case KW_INTEGER: 
    eat(KW_INTEGER);
    type =  makeIntType();
    break;
  case KW_CHAR: 
    eat(KW_CHAR); 
    type = makeCharType();
    break;
  case KW_ARRAY:
    eat(KW_ARRAY);
    eat(SB_LSEL);
    eat(TK_NUMBER);

    arraySize = currentToken->value;

    eat(SB_RSEL);
    eat(KW_OF);
    elementType = compileType();
    type = makeArrayType(arraySize, elementType);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredType(currentToken->string);
    type = duplicateType(obj->typeAttrs->actualType);
    break;
  default:
    error(ERR_INVALID_TYPE, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return type;
}

Type* compileBasicType(void) {
  Type* type = NULL;

  switch (lookAhead->tokenType) {
  case KW_INTEGER: 
    eat(KW_INTEGER); 
    type = makeIntType();
    break;
  case KW_CHAR: 
    eat(KW_CHAR); 
    type = makeCharType();
    break;
  default:
    error(ERR_INVALID_BASICTYPE, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return type;
}

void compileParams(void) {
  if (lookAhead->tokenType == SB_LPAR) {
    eat(SB_LPAR);
    compileParam();
    while (lookAhead->tokenType == SB_SEMICOLON) {
      eat(SB_SEMICOLON);
      compileParam();
    }
    eat(SB_RPAR);
  }
}

void compileParam(void) {
  Object* param;
  Type* type;
  enum ParamKind paramKind = PARAM_VALUE;

  if (lookAhead->tokenType == KW_VAR) {
    paramKind = PARAM_REFERENCE;
    eat(KW_VAR);
  }

  eat(TK_IDENT);
  checkFreshIdent(currentToken->string);
  param = createParameterObject(currentToken->string, paramKind);
  eat(SB_COLON);
  type = compileBasicType();
  param->paramAttrs->type = type;
  declareObject(param);
}

void compileStatements(void) {
  compileStatement();
  while (lookAhead->tokenType == SB_SEMICOLON) {
    eat(SB_SEMICOLON);
    compileStatement();
  }
}

void compileStatement(void) {
  switch (lookAhead->tokenType) {
  case TK_IDENT:
    compileAssignSt();
    break;
  case KW_CALL:
    compileCallSt();
    break;
  case KW_BEGIN:
    compileGroupSt();
    break;
  case KW_IF:
    compileIfSt();
    break;
  case KW_WHILE:
    compileWhileSt();
    break;
  case KW_FOR:
    compileForSt();
    break;
    // EmptySt needs to check FOLLOW tokens
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
    break;
    // Error occurs
  default:
    error(ERR_INVALID_STATEMENT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
}

Type* compileLValue(int* resultReg) {
  Object* var;
  Type* varType = NULL;

  eat(TK_IDENT);
  
  var = checkDeclaredLValueIdent(currentToken->string);

  switch (var->kind) {
  case OBJ_VARIABLE:
    *resultReg = genVariableAddress(var);

    if (var->varAttrs->type->typeClass == TP_ARRAY) {
      varType = compileIndexes(var->varAttrs->type, resultReg);
    }
    else
      varType = var->varAttrs->type;
    break;
  case OBJ_PARAMETER:
    if (var->paramAttrs->kind == PARAM_VALUE)
      *resultReg = genParameterAddress(var);
    else{
      *resultReg = allocateRegister();
      genParameterValue(var, *resultReg);
    } 

    varType = var->paramAttrs->type;
    break;
  case OBJ_FUNCTION:
    *resultReg = genReturnValueAddress(var);
    varType = var->funcAttrs->returnType;
    break;
  default: 
    error(ERR_INVALID_LVALUE,currentToken->lineNo, currentToken->colNo);
  }

  return varType;
}

typedef struct {
  Type** varTypes;
  int count;
  int capacity;
} AssignBuffer;

void initAssignBuffer(AssignBuffer* buffer){
  buffer->varTypes = NULL;
  buffer->count = 0;
  buffer->capacity = 0;
}

void addAssignType(AssignBuffer* buffer, Type* type){
  if(buffer->count >= buffer->capacity){
    buffer->capacity = buffer->capacity == 0 ? 4 : buffer->capacity * 2;
    buffer->varTypes = realloc(buffer->varTypes, buffer->capacity * sizeof(Type*));
    if(buffer->varTypes == NULL){
      fprintf(stderr, "Memory allocation failed\n");
      exit(1);
    }
  }
  buffer->varTypes[buffer->count++] = type;
}

void compileAssignSt() {
  Type* expType;
  AssignBuffer buffer;
  initAssignBuffer(&buffer);
  int addrReg, tempReg;
  int valueReg;
  int varCount = 0;
  int expCount = 0;
  int frameOffset = symtab->currentScope->frameSize;

  do {
    addAssignType(&buffer, compileLValue(&addrReg));
    tempReg = allocateRegister();
    genLA(tempReg, 0, frameOffset + varCount * 4);
    genST(tempReg, addrReg);
    freeRegister(addrReg);
    freeRegister(tempReg);
    varCount++;
    if(lookAhead->tokenType != SB_COMMA)
      break;
    eat(SB_COMMA);
  } while(1);
  if (varCount * 8 > symtab->currentScope->tempSize) {
    symtab->currentScope->tempSize = varCount * 8;
  }
  eat(SB_ASSIGN);
  do{
    valueReg = -1;
    expType = compileExpression(&valueReg);
    if(expCount >= varCount) error(ERR_TYPE_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
    checkTypeEquality(expType, buffer.varTypes[expCount]);
    tempReg = allocateRegister();
    genLA(tempReg, 0, frameOffset + varCount * 4 + expCount * 4);
    genST(tempReg, valueReg);
    freeRegister(valueReg);
    freeRegister(tempReg);
    expCount++;
    if(lookAhead->tokenType != SB_COMMA)
      break;
    eat(SB_COMMA);
  } while(1);
  if(varCount != expCount) error(ERR_TYPE_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
  for(int i = 0; i < varCount; i++){
    addrReg = allocateRegister();
    tempReg = allocateRegister();
    genLV(addrReg, 0, frameOffset + i * 4);
    genLV(tempReg, 0, frameOffset + varCount * 4 + i * 4);
    genST(addrReg, tempReg);
    freeRegister(addrReg);
    freeRegister(tempReg);
  }
  free(buffer.varTypes);
}

void compileCallSt(void) {
  Object* proc;

  eat(KW_CALL);
  eat(TK_IDENT);

  proc = checkDeclaredProcedure(currentToken->string);
  compileArguments(proc->procAttrs->paramList);
  
  if (isPredefinedProcedure(proc)) {
    int argReg = -1;
    if (proc->procAttrs->paramCount > 0) {
      argReg = allocateRegister();
      genPOP(argReg);
    }
    genPredefinedProcedureCall(proc, argReg);
    if (argReg != -1) {
      freeRegister(argReg);
    }
  } else {
    genProcedureCall(proc);
    genDCT(proc->procAttrs->paramCount * 4);
  }
}

void compileGroupSt(void) {
  eat(KW_BEGIN);
  compileStatements();
  eat(KW_END);
}

void compileIfSt(void) {
  Instruction* fjInstruction;
  Instruction* jInstruction;
  int condReg;

  eat(KW_IF);
  compileCondition(&condReg);
  eat(KW_THEN);

  fjInstruction = genFJ(-1, condReg);
  freeRegister(condReg);
  compileStatement();
  if (lookAhead->tokenType == KW_ELSE) {
    jInstruction = genJ(DC_VALUE);
    updateFJ(fjInstruction, getCurrentCodeAddress());
    eat(KW_ELSE);
    compileStatement();
    updateJ(jInstruction, getCurrentCodeAddress());
  } else {
    updateFJ(fjInstruction, getCurrentCodeAddress());
  }
}

void compileWhileSt(void) {
  CodeAddress beginWhile;
  Instruction* fjInstruction;
  int condReg;

  beginWhile = getCurrentCodeAddress();
  eat(KW_WHILE);
  compileCondition(&condReg);
  fjInstruction = genFJ(-1, condReg);
  freeRegister(condReg);
  eat(KW_DO);
  compileStatement();
  genJ(beginWhile);
  updateFJ(fjInstruction, getCurrentCodeAddress());
}

void compileForSt(void) {
  CodeAddress beginLoop;
  Instruction* fjInstruction;
  Type* varType;
  Type* type;

  int addrReg, valueReg, limitReg;
  int addrSlotReg, limitSlotReg;
  int currentReg, condReg, oneReg, offsetReg;

  eat(KW_FOR);

  varType = compileLValue(&addrReg);
  checkIntType(varType);

  // Initialize loop variable
  eat(SB_ASSIGN);

  valueReg = -1;
  type = compileExpression(&valueReg);
  checkTypeEquality(varType, type);

  genST(addrReg, valueReg);
  freeRegister(valueReg);

  // Push address of loop variable onto stack
  genINT(4);
  genST(2, addrReg);
  freeRegister(addrReg);

  // Evaluate upper bound only once
  eat(KW_TO);

  limitReg = -1;
  type = compileExpression(&limitReg);
  checkTypeEquality(varType, type);

  // Push upper bound onto stack
  genINT(4);
  genST(2, limitReg);
  freeRegister(limitReg);

  // Stack layout:
  // 0(sp): upper bound
  // 4(sp): address of loop variable

  beginLoop = getCurrentCodeAddress();

  // Load address of loop variable from 4(sp)
  addrReg = allocateRegister();
  addrSlotReg = allocateRegister();
  offsetReg = allocateRegister();

  genCV(addrSlotReg, 2);
  genLC(offsetReg, 4);
  genAD(addrSlotReg, addrSlotReg, offsetReg);
  genLI(addrReg, addrSlotReg);

  freeRegister(addrSlotReg);
  freeRegister(offsetReg);

  // Load current value of loop variable
  currentReg = allocateRegister();
  genLI(currentReg, addrReg);

  // Load upper bound from 0(sp)
  limitSlotReg = allocateRegister();
  limitReg = allocateRegister();

  genCV(limitSlotReg, 2);
  genLI(limitReg, limitSlotReg);

  freeRegister(limitSlotReg);

  // Check current <= upper bound
  condReg = allocateRegister();
  genLE(condReg, currentReg, limitReg);
  fjInstruction = genFJ(-1, condReg);

  freeRegister(currentReg);
  freeRegister(condReg);
  freeRegister(limitReg);
  freeRegister(addrReg);

  eat(KW_DO);
  compileStatement();

  // Reload address of loop variable from 4(sp)
  addrReg = allocateRegister();
  addrSlotReg = allocateRegister();
  offsetReg = allocateRegister();

  genCV(addrSlotReg, 2);
  genLC(offsetReg, 4);
  genAD(addrSlotReg, addrSlotReg, offsetReg);
  genLI(addrReg, addrSlotReg);

  freeRegister(addrSlotReg);
  freeRegister(offsetReg);

  // Increment loop variable
  currentReg = allocateRegister();
  oneReg = allocateRegister();

  genLI(currentReg, addrReg);
  genLC(oneReg, 1);
  genAD(currentReg, currentReg, oneReg);
  genST(addrReg, currentReg);

  freeRegister(currentReg);
  freeRegister(oneReg);
  freeRegister(addrReg);

  genJ(beginLoop);

  updateFJ(fjInstruction, getCurrentCodeAddress());

  // Pop loop state from stack
  genDCT(8);
}

void compileArgument(Object* param) {
  Type* type;
  int argReg = -1;

  if (param->paramAttrs->kind == PARAM_VALUE) {
    type = compileExpression(&argReg);
    checkTypeEquality(type, param->paramAttrs->type);
  } else {
    type = compileLValue(&argReg);
    checkTypeEquality(type, param->paramAttrs->type);
  }
  genINT(4);
  genST(2, argReg); // sw argReg, 0(sp)
  freeRegister(argReg);
}

void compileArguments(ObjectNode* paramList) {
  ObjectNode* node = paramList;

  switch (lookAhead->tokenType) {
  case SB_LPAR:
    eat(SB_LPAR);
    if (node == NULL)
      error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
    compileArgument(node->object);
    node = node->next;

    while (lookAhead->tokenType == SB_COMMA) {
      eat(SB_COMMA);
      if (node == NULL)
	error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
      compileArgument(node->object);
      node = node->next;
    }

    if (node != NULL)
      error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
    
    eat(SB_RPAR);
    break;
    // Check FOLLOW set 
  case SB_TIMES:
  case SB_SLASH:
  case SB_PLUS:
  case SB_MINUS:
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    break;
  default:
    error(ERR_INVALID_ARGUMENTS, lookAhead->lineNo, lookAhead->colNo);
  }
}

void compileCondition(int* resultReg) {
  Type* type1;
  Type* type2;
  TokenType op;
  int reg1 = -1;
  int reg2 = -1;
  type1 = compileExpression(&reg1);
  checkBasicType(type1);

  op = lookAhead->tokenType;
  switch (op) {
  case SB_EQ:
    eat(SB_EQ);
    break;
  case SB_NEQ:
    eat(SB_NEQ);
    break;
  case SB_LE:
    eat(SB_LE);
    break;
  case SB_LT:
    eat(SB_LT);
    break;
  case SB_GE:
    eat(SB_GE);
    break;
  case SB_GT:
    eat(SB_GT);
    break;
  default:
    error(ERR_INVALID_COMPARATOR, lookAhead->lineNo, lookAhead->colNo);
  }
  type2 = compileExpression(&reg2);
  checkTypeEquality(type1,type2);
  *resultReg = allocateRegister();
  switch (op) {
  case SB_EQ:
    genEQ(*resultReg, reg1, reg2);
    break;
  case SB_NEQ:
    genNE(*resultReg, reg1, reg2);
    break;
  case SB_LE:
    genLE(*resultReg, reg1, reg2);
    break;
  case SB_LT:
    genLT(*resultReg, reg1, reg2);
    break;
  case SB_GE:
    genGE(*resultReg, reg1, reg2);
    break;
  case SB_GT:
    genGT(*resultReg, reg1, reg2);
    break;
  default:
    break;
  }
  freeRegister(reg1);
  freeRegister(reg2);
}

Type* compileExpression(int* resultReg) {
  Type* type;
  
  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    type = compileExpression2(resultReg);
    checkIntType(type);
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    type = compileExpression2(resultReg);
    checkIntType(type);
    genNEG(*resultReg, *resultReg);
    break;
  default:
    type = compileExpression2(resultReg);
  }
  return type;
}

Type* compileExpression2(int* resultReg) {
  Type* type;

  type = compileTerm(resultReg);
  type = compileExpression3(type, resultReg);

  return type;
}


Type* compileExpression3(Type* argType1, int* resultReg) {
  Type* argType2;
  Type* resultType = NULL;
  int rhs;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    checkIntType(argType1);
    argType2 = compileTerm(&rhs);
    checkIntType(argType2);

    genAD(*resultReg, *resultReg, rhs);
    freeRegister(rhs);

    resultType = compileExpression3(argType1, resultReg);
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    checkIntType(argType1);

    rhs = -1;
    argType2 = compileTerm(&rhs);
    checkIntType(argType2);

    genSB(*resultReg, *resultReg, rhs);
    freeRegister(rhs);

    resultType = compileExpression3(argType1, resultReg);
    break;
    // check the FOLLOW set
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    resultType = argType1;
    break;
  default:
    error(ERR_INVALID_EXPRESSION, lookAhead->lineNo, lookAhead->colNo);
  }
  return resultType;
}

Type* compileTerm(int* resultReg) {
  Type* type;
  type = compileFactor(resultReg);
  type = compileTerm2(type, resultReg);

  return type;
}

Type* compileTerm2(Type* argType1, int* resultReg) {
  Type* argType2;
  Type* resultType = NULL;
  int rhs;

  switch (lookAhead->tokenType) {
  case SB_TIMES:
    eat(SB_TIMES);
    checkIntType(argType1);
    argType2 = compileFactor(&rhs);
    checkIntType(argType2);

    genML(*resultReg, *resultReg, rhs);
    freeRegister(rhs);

    resultType = compileTerm2(argType1, resultReg);
    break;
  case SB_SLASH:
    eat(SB_SLASH);
    checkIntType(argType1);
    rhs = -1;
    argType2 = compileFactor(&rhs);
    checkIntType(argType2);

    genDV(*resultReg, *resultReg, rhs);
    freeRegister(rhs);

    resultType = compileTerm2(argType1, resultReg);
    break;
    // check the FOLLOW set
  case SB_PLUS:
  case SB_MINUS:
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    resultType = argType1;
    break;
  default:
    error(ERR_INVALID_TERM, lookAhead->lineNo, lookAhead->colNo);
  }
  return resultType;
}

Type* compileFactor(int* resultReg) {
  Type* type = NULL;
  Object* obj;

  switch (lookAhead->tokenType) {
  case KW_SUM:
    eat(KW_SUM);
    type = compileExpression(resultReg);
    checkIntType(type);
    while(lookAhead->tokenType == SB_COMMA){
      eat(SB_COMMA);
      int rhs = -1;
      type = compileExpression(&rhs);
      checkIntType(type);
      genAD(*resultReg, *resultReg, rhs);
      freeRegister(rhs);
    }
    break;
  case TK_NUMBER:
    eat(TK_NUMBER);
    type = intType;
    *resultReg = allocateRegister();
    genLC(*resultReg, currentToken->value);
    break;
  case TK_CHAR:
    eat(TK_CHAR);
    type = charType;
    *resultReg = allocateRegister();
    genLC(*resultReg, currentToken->value);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredIdent(currentToken->string);

    switch (obj->kind) {
    case OBJ_CONSTANT:
      switch (obj->constAttrs->value->type) {
      case TP_INT:
	      type = intType;
	      *resultReg = allocateRegister();
	      genLC(*resultReg, obj->constAttrs->value->intValue);
	      break;
      case TP_CHAR:
	      type = charType;
	      *resultReg = allocateRegister();
	      genLC(*resultReg, obj->constAttrs->value->charValue);
	      break;
      default:
	      break;
      }
      break;
    case OBJ_VARIABLE:
      if (obj->varAttrs->type->typeClass == TP_ARRAY) {
	      *resultReg = genVariableAddress(obj);
	      type = compileIndexes(obj->varAttrs->type, resultReg);
	      genLI(*resultReg, *resultReg);
      } else {
	      type = obj->varAttrs->type;
        *resultReg = allocateRegister();
	      genVariableValue(obj, *resultReg);
      }
      break;
    case OBJ_PARAMETER:
      type = obj->paramAttrs->type;
      *resultReg = allocateRegister();
      genParameterValue(obj, *resultReg);
      if (obj->paramAttrs->kind == PARAM_REFERENCE)
	      genLI(*resultReg, *resultReg);
      break;
    case OBJ_FUNCTION: // Cần kiểm tra thêm
      if (isPredefinedFunction(obj)) {
        *resultReg = allocateRegister();
	      compileArguments(obj->funcAttrs->paramList);
	      genPredefinedFunctionCall(obj, *resultReg);
      } else {
        *resultReg = allocateRegister();
        RegisterSaveInfo saveInfo = saveRegisters(*resultReg);
        genINT(4);
        compileArguments(obj->funcAttrs->paramList);
        genFunctionCall(obj, *resultReg);
        genDCT(4 + obj->funcAttrs->paramCount * 4); 
        restoreRegisters(saveInfo);
      }
      type = obj->funcAttrs->returnType;
      break;
    default: 
      error(ERR_INVALID_FACTOR,currentToken->lineNo, currentToken->colNo);
      break;
    }
    break;
  case SB_LPAR:
    eat(SB_LPAR);
    type = compileExpression(resultReg);
    eat(SB_RPAR);
    break;
  default:
    error(ERR_INVALID_FACTOR, lookAhead->lineNo, lookAhead->colNo);
  }
  
  return type;
}

Type* compileIndexes(Type* arrayType, int* resultReg) {
  Type* type;
  int indexReg;
  
  while (lookAhead->tokenType == SB_LSEL) {
    eat(SB_LSEL);
    indexReg = -1;
    type = compileExpression(&indexReg);
    checkIntType(type);
    checkArrayType(arrayType);

    int sizeReg = allocateRegister();
    genLC(sizeReg, sizeOfType(arrayType->elementType));
    genML(indexReg, indexReg, sizeReg);
    genAD(*resultReg, *resultReg, indexReg);
    freeRegister(sizeReg);
    freeRegister(indexReg);

    arrayType = arrayType->elementType;
    eat(SB_RSEL);
  }
  checkBasicType(arrayType);
  return arrayType;
}

int compile(char *fileName) {
  if (openInputStream(fileName) == IO_ERROR)
    return IO_ERROR;

  currentToken = NULL;
  lookAhead = getValidToken();

  initSymTab();

  compileProgram();

  cleanSymTab();
  free(currentToken);
  free(lookAhead);
  closeInputStream();
  return IO_SUCCESS;

}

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

Token *currentToken;
Token *lookAhead;

extern Type* intType;
extern Type* charType;
extern SymTab* symtab;

static OpCode conditionOp;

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

  beginMainProgram(program->name);

  enterBlock(program->progAttrs->scope);
  eat(SB_SEMICOLON);
  compileBlock();
  eat(SB_PERIOD);
  genExitProgram();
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
      if (symtab->currentScope == symtab->program->progAttrs->scope) {
        addGlobalVariable(varObj->name, sizeOfType(varType));
      }
      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  } 
}
void compileBlock(void) {
  compileConstDecls();
  compileTypeDecls();
  compileVarDecls();
  compileSubDecls();

  compileBlockBody();
}

void compileBlockBody(void) {
  eat(KW_BEGIN);
  compileStatements();
  eat(KW_END);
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
  declareObject(funcObj);
  enterBlock(funcObj->funcAttrs->scope);

  compileParams();
  eat(SB_COLON);

  returnType = compileBasicType();
  funcObj->funcAttrs->returnType = returnType;

  eat(SB_SEMICOLON);

  compileConstDecls();
  compileTypeDecls();
  compileVarDecls();

  beginProcedure(funcObj);

  compileSubDecls();
  compileBlockBody();

  genLoadFunctionReturnValue(funcObj);
  genReturnFromSubroutine();

  endProcedure();

  eat(SB_SEMICOLON);
  exitBlock();
}

void compileProcDecl(void) {
  Object* procObj;

  eat(KW_PROCEDURE);
  eat(TK_IDENT);
  checkFreshIdent(currentToken->string);
  procObj = createProcedureObject(currentToken->string);
  declareObject(procObj);
  enterBlock(procObj->procAttrs->scope);

  compileParams();
  eat(SB_SEMICOLON);

  compileConstDecls();
  compileTypeDecls();
  compileVarDecls();

  beginProcedure(procObj);

  compileSubDecls();
  compileBlockBody();

  genReturnFromSubroutine();
  endProcedure();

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

Type* compileLValue(void) {
  Object* var;
  Type* varType = NULL;

  eat(TK_IDENT);
  
  var = checkDeclaredLValueIdent(currentToken->string);

  switch (var->kind) {
  case OBJ_VARIABLE:
    genVariableAddress(var);

    if (var->varAttrs->type->typeClass == TP_ARRAY) {
      varType = compileIndexes(var->varAttrs->type);
    }
    else
      varType = var->varAttrs->type;
    break;
  case OBJ_PARAMETER:
    genParameterLValueAddress(var);
    varType = var->paramAttrs->type;
    break;
  case OBJ_FUNCTION:
    genFunctionReturnAddress(var);
    varType = var->funcAttrs->returnType;
    break;
  default: 
    error(ERR_INVALID_LVALUE,currentToken->lineNo, currentToken->colNo);
  }

  return varType;
}

void compileAssignSt(void) {
    Type* lhsTypes[100];
    int count = 0;
    int rhsCount = 0;
    int i;

    Register addressReg;
    Register valueReg;

    Object* lhsObject;

    // Nhận diện LHS đầu tiên
    lhsObject = checkDeclaredLValueIdent(lookAhead->string);

    // Biến cục bộ thông thường: có thể store trực tiếp qua FP
    int directStore =
        lhsObject->kind == OBJ_VARIABLE &&
        lhsObject->varAttrs->type->typeClass != TP_ARRAY &&
        lhsObject->varAttrs->scope == symtab->currentScope;

    if (directStore) {
        eat(TK_IDENT);
        lhsTypes[count] = lhsObject->varAttrs->type;
    } else {
        lhsTypes[count] = compileLValue();
    }

    count++;

    // TRƯỜNG HỢP 1: Phép gán đơn
    if (lookAhead->tokenType != SB_COMMA) {

        // Lưu địa chỉ trước khi compile RHS
        if (!directStore) {
            addressReg = getTopRegister();
        }

        eat(SB_ASSIGN);

        Type* expType = compileExpression();
        checkTypeEquality(lhsTypes[0], expType);

        valueReg = getTopRegister();

        if (directStore) {
            genStoreVariable(lhsObject);
        } else {
            genStoreMemory(valueReg, addressReg, 0);
            popRegister();
            popRegister();
        }

        return;
    }

    // TRƯỜNG HỢP 2: Multiple assignment

    // Nếu LHS đầu tiên là biến cục bộ,
    // tạo địa chỉ để lưu vào stack như cơ chế cũ.
    if (directStore) {
        genVariableAddress(lhsObject);
    }

    genPushStack(getTopRegister());
    popRegister();

    while (lookAhead->tokenType == SB_COMMA) {
        eat(SB_COMMA);

        if (count >= 100)
            error(ERR_INVALID_LVALUE,
                  currentToken->lineNo, currentToken->colNo);

        lhsTypes[count] = compileLValue();

        genPushStack(getTopRegister());
        popRegister();

        count++;
    }

    eat(SB_ASSIGN);

    // Compile các biểu thức RHS
    do {
        Type* expType = compileExpression();

        if (rhsCount >= count)
            error(ERR_INVALID_EXPRESSION,
                  currentToken->lineNo, currentToken->colNo);

        checkTypeEquality(lhsTypes[rhsCount], expType);

        genPushStack(getTopRegister());
        popRegister();

        rhsCount++;

        if (lookAhead->tokenType != SB_COMMA)
            break;

        eat(SB_COMMA);
    } while (1);

    if (rhsCount != count)
        error(ERR_INVALID_EXPRESSION,
              currentToken->lineNo, currentToken->colNo);

    // Gán giá trị RHS vào các địa chỉ LHS
    for (i = 0; i < count; i++) {
        int valueOffset = 4 * (count - 1 - i);
        int addressOffset = 4 * count + valueOffset;

        genLoadStack(R_T1, valueOffset);
        genLoadStack(R_T0, addressOffset);
        genStoreMemory(R_T1, R_T0, 0);
    }

    genAddImmediate(R_SP, R_SP, 8 * count);
}

void compileCallSt(void) {
  Object* proc;

  eat(KW_CALL);
  eat(TK_IDENT);

  proc = checkDeclaredProcedure(currentToken->string);
  compileArguments(proc->procAttrs->paramList);

  if (isPredefinedProcedure(proc))
    genPredefinedProcedureCall(proc);
  else
    genProcedureCall(proc);
}

void compileGroupSt(void) {
  eat(KW_BEGIN);
  compileStatements();
  eat(KW_END);
}

void compileIfSt(void) {
    int elseLabel = createLabel();
    int endLabel = createLabel();
    eat(KW_IF);
    compileCondition();
    eat(KW_THEN);
    genBranchFalse(conditionOp, elseLabel);
    compileStatement();
    if (lookAhead->tokenType == KW_ELSE) {
        genJump(endLabel);
        placeLabel(elseLabel);
        eat(KW_ELSE);
        compileStatement();
        placeLabel(endLabel);
    } else {
        placeLabel(elseLabel);
    }
}

void compileWhileSt(void) {
    int beginLabel = createLabel();
    int endLabel = createLabel();
    placeLabel(beginLabel);
    eat(KW_WHILE);
    compileCondition();
    genBranchFalse(conditionOp, endLabel);
    eat(KW_DO);
    compileStatement();
    genJump(beginLabel);
    placeLabel(endLabel);
}

void compileForSt(void) {
    Type* varType;
    Type* type;

    int beginLabel, endLabel;

    Register addressReg;
    Register limitReg;
    Register valueReg;

    eat(KW_FOR);

    // 1. Compile loop variable address
    varType = compileLValue();
    addressReg = getTopRegister();

    eat(SB_ASSIGN);

    // 2. Compile initial value
    type = compileExpression();
    checkTypeEquality(varType, type);

    valueReg = getTopRegister();

    // Store initial value into loop variable
    genStoreMemory(valueReg, addressReg, 0);
    popRegister();

    // 3. Compile upper bound
    eat(KW_TO);

    type = compileExpression();
    checkTypeEquality(varType, type);

    limitReg = getTopRegister();

    // 4. Allocate a register for temporary value
    pushRegister();
    valueReg = getTopRegister();

    beginLabel = createLabel();
    endLabel = createLabel();

    // 5. Loop condition
    placeLabel(beginLabel);

    genLoadMemory(valueReg, addressReg, 0);

    genBranchRegisters(
        RV_BGT,
        valueReg,
        limitReg,
        endLabel
    );

    // 6. Loop body
    eat(KW_DO);
    compileStatement();

    // 7. Increment loop variable
    genLoadMemory(valueReg, addressReg, 0);
    genAddImmediate(valueReg, valueReg, 1);
    genStoreMemory(valueReg, addressReg, 0);

    genJump(beginLabel);

    // 8. End loop
    placeLabel(endLabel);

    popRegister(); // valueReg
    popRegister(); // limitReg
    popRegister(); // addressReg
}

void compileArgument(Object* param, int argIndex) {
    Type* type;

    if (param->paramAttrs->kind == PARAM_VALUE) {
        type = compileExpression();
        checkTypeEquality(type, param->paramAttrs->type);
    } else {
        type = compileLValue();
        checkTypeEquality(type, param->paramAttrs->type);
    }
}

void compileArguments(ObjectNode* paramList) {
  ObjectNode* node = paramList;
  int argIndex = 0;

  switch (lookAhead->tokenType) {
  case SB_LPAR:
    eat(SB_LPAR);
    if (node == NULL)
      error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
    compileArgument(node->object, argIndex++);
    node = node->next;

    while (lookAhead->tokenType == SB_COMMA) {
      eat(SB_COMMA);
      if (node == NULL)
	error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
      compileArgument(node->object, argIndex++);
      node = node->next;
    }

    if (node != NULL)
      error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
    
    eat(SB_RPAR);
    genMoveTopToArgumentRegisters(argIndex);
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

void compileCondition(void) {
    Type* type1;
    Type* type2;

    type1 = compileExpression();
    checkBasicType(type1);

    switch (lookAhead->tokenType) {
    case SB_EQ:
        conditionOp = RV_BEQ;
        eat(SB_EQ);
        break;
    case SB_NEQ:
        conditionOp = RV_BNE;
        eat(SB_NEQ);
        break;
    case SB_LE:
        conditionOp = RV_BLE;
        eat(SB_LE);
        break;
    case SB_LT:
        conditionOp = RV_BLT;
        eat(SB_LT);
        break;
    case SB_GE:
        conditionOp = RV_BGE;
        eat(SB_GE);
        break;
    case SB_GT:
        conditionOp = RV_BGT;
        eat(SB_GT);
        break;
    default:
        error(ERR_INVALID_COMPARATOR,
              lookAhead->lineNo, lookAhead->colNo);
        return;
    }
    type2 = compileExpression();
    checkTypeEquality(type1, type2);
}

Type* compileExpression(void) {
  Type* type;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    type = compileExpression2();
    checkIntType(type);
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    type = compileExpression2();
    checkIntType(type);
    genNeg();
    break;
  default:
    type = compileExpression2();
  }
  return type;
}

Type* compileExpression2(void) {
  Type* type;

  type = compileTerm();
  type = compileExpression3(type);

  return type;
}


Type* compileExpression3(Type* argType1) {
  Type* argType2;
  Type* resultType = NULL;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    checkIntType(argType1);

    argType2 = compileTerm();
    checkIntType(argType2);

    genAdd();
    resultType = compileExpression3(argType1);
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    checkIntType(argType1);

    argType2 = compileTerm();
    checkIntType(argType2);

    genSub();
    resultType = compileExpression3(argType1);
    break;
  case KW_RETURN:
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

Type* compileTerm(void) {
  Type* type;
  type = compileFactor();
  type = compileTerm2(type);

  return type;
}

Type* compileTerm2(Type* argType1) {
  Type* argType2;
  Type* resultType = NULL;

  switch (lookAhead->tokenType) {
  case SB_TIMES:
    eat(SB_TIMES);
    checkIntType(argType1);

    argType2 = compileFactor();
    checkIntType(argType2);

    genMul();
    resultType = compileTerm2(argType1);
    break;
  case SB_SLASH:
    eat(SB_SLASH);
    checkIntType(argType1);

    argType2 = compileFactor();
    checkIntType(argType2);

    genDiv();
    resultType = compileTerm2(argType1);
    break;
  case KW_RETURN:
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

Type* compileFactor(void) {
  Type* type = NULL;
  Type* type1 = NULL;
  Object* obj;
  switch (lookAhead->tokenType) {
  case KW_IF: {
    int elseLabel = createLabel();
    int endLabel = createLabel();
    Type* trueType;
    Type* falseType;

    eat(KW_IF);

    // Compile điều kiện
    compileCondition();
    genBranchFalse(conditionOp, elseLabel);

    // Nhánh TRUE: RETURN expression
    eat(KW_RETURN);
    trueType = compileExpression();

    // Nhảy qua nhánh ELSE
    genJump(endLabel);

    // Giải phóng register trên stack quản lý
    // để nhánh ELSE dùng lại đúng register đó
    popRegister();

    // Nhánh FALSE
    placeLabel(elseLabel);
    eat(KW_ELSE);
    eat(KW_RETURN);

    falseType = compileExpression();
    checkTypeEquality(trueType, falseType);

    placeLabel(endLabel);

    type = trueType;
    break;
  }
  case KW_SUM:
    eat(KW_SUM);

    type = compileExpression();
    checkIntType(type);
    while (lookAhead->tokenType == SB_COMMA) {
      eat(SB_COMMA);
      type1 = compileExpression();
      checkIntType(type1);
      genAdd();
    }
    break;
  case TK_NUMBER:
    eat(TK_NUMBER);
    type = intType;
    genLoadConstant(currentToken->value);
    break;
  case TK_CHAR:
    eat(TK_CHAR);
    type = charType;
    genLoadConstant((int)currentToken->string[0]);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredIdent(currentToken->string);
    switch (obj->kind) {
    case OBJ_CONSTANT:
      if (obj->constAttrs->value->type == TP_INT) {
        type = intType;
        genLoadConstant(obj->constAttrs->value->intValue);
      } else {
        type = charType;
        genLoadConstant(obj->constAttrs->value->charValue);
      }
      break;
    case OBJ_VARIABLE:
      if (obj->varAttrs->type->typeClass == TP_ARRAY) {
        genVariableAddress(obj);
        type = compileIndexes(obj->varAttrs->type);
        genLoadIndirect();
      } else {
        type = obj->varAttrs->type;
        genLoadVariable(obj);
      }
      break;
    case OBJ_PARAMETER:
      type = obj->paramAttrs->type;
      genParameterValue(obj);

      if (obj->paramAttrs->kind == PARAM_REFERENCE)
        genLoadIndirect();
      break;
    case OBJ_FUNCTION:
      compileArguments(obj->funcAttrs->paramList);

      if (isPredefinedFunction(obj))
        genPredefinedFunctionCall(obj);
      else
        genFunctionCall(obj);

      type = obj->funcAttrs->returnType;
      break;
    default:
      error(ERR_INVALID_FACTOR, currentToken->lineNo, currentToken->colNo);
      break;
    }
    break;
  case SB_LPAR:
    eat(SB_LPAR);
    type = compileExpression();
    eat(SB_RPAR);
    break;
  default:
    error(ERR_INVALID_FACTOR, lookAhead->lineNo, lookAhead->colNo);
  }

  return type;
}

Type* compileIndexes(Type* arrayType) {
  Type* type;

  
  while (lookAhead->tokenType == SB_LSEL) {
    eat(SB_LSEL);
    type = compileExpression();
    checkIntType(type);
    checkArrayType(arrayType);

    genLoadConstant(sizeOfType(arrayType->elementType));
    genMul();
    genAdd();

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

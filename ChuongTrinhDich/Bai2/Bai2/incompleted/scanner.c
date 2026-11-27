/* Scanner
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 */


/*
Sinh viên Lương Quý Hiếu, MSSV: 20235711
Sử dụng AI: Gemini
Mục đích sử dụng: 
- Đọc hiểu cấu trúc các file trong project, cách thức hoạt động của từng hàm trong các file (do không có chú thích gốc và thời gian trên lớp tương đối ngắn).
- Sau khi đã hiểu cấu trúc, prompt AI viết thử các hàm skipComment, readConstChar và 1 phần các hàm trong getToken không có chú thích. Sau đó em tự viết lại code và tự bổ sung chú thích, 
các hàm readIdentKeyword và readNumber em tự viết, sau đó prompt AI yêu cầu kiểm tra code và phát hiện lỗi, từ đó tự chỉnh sửa để học theo.
- Ở phần 2, em sử dụng AI để viết code phần STRING và toán tử MOD, các phần còn lại tương tự nên em tự viết.
- Các ví dụ mới ngoài 7 ví dụ ban đầu để kiểm tra testcase em prompt AI tạo test để chạy thử với các hàm xem biên dịch từ vựng thế nào, kết quả code của em đã chạy đúng, không có lỗi.
Chú ý: 2 file code example-1 và 5 có lỗi không trùng khớp giữa file test và file result. Em quyết định giữ nguyên file result, chỉnh lại file test và kết quả cuối cùng đã đúng.
*/
#include <stdio.h>
#include <stdlib.h>

#include "reader.h"
#include "charcode.h"
#include "token.h"
#include "error.h"


extern int lineNo;
extern int colNo;
extern int currentChar;

extern CharCode charCodes[];

/***************************************************************/

void skipBlank() {
  while (currentChar != EOF && charCodes[currentChar] == CHAR_SPACE)
    readChar();
}

void skipComment(int openLine, int openCol) { //xử lí comment dạng (* ... *) 
  // TODO - done
  int state = 0; // 0 là bình thường, 1 là vừa gặp kí tự *
  while(currentChar != EOF && state < 2){
    switch(charCodes[currentChar]){
    case CHAR_TIMES: //gặp kí tự *
      state = 1;
      break;
    case CHAR_RPAR:
      if(state == 1)
        state = 2; //đã khớp chuỗi *) 
      else state = 0;
      break;
    default:
      state = 0;
    }
    readChar();
  }
  //nếu đọc đến hết file mà comment chưa được đóng lại, thông báo lỗi chú thích
  if(state != 2){
    error(ERR_ENDOFCOMMENT, openLine, openCol);
  }
}

void skipLineComment(){
  while(currentChar != EOF && currentChar != '\n'){
    readChar();
  }
  if(currentChar == '\n'){
    readChar(); 
  }
}

Token* readIdentKeyword(void) {
  // TODO - done
  //Ident có 2 dạng: từ khóa KW hoặc token TK. Ban đầu khai báo là 1 TK_NONE do chưa có định dạng cụ thể
  //Sau tính toán nếu nó thuộc 1 vào 1 KW thì sẽ cập nhật bằng hàm check, nếu không trả về TK_NONE -> nó là 1 TK_IDENT (tên biến)
  Token *token = makeToken(TK_NONE, lineNo, colNo);
  int count = 0;
  while(currentChar != EOF && (charCodes[currentChar] == CHAR_LETTER || charCodes[currentChar] == CHAR_DIGIT)){
    if(count < MAX_IDENT_LEN){
      token->string[count++] = currentChar; 
    }
    else{ //tên biến quá dài
      error(ERR_IDENTTOOLONG, token->lineNo, token->colNo);
      return token;
    }
    readChar();
  }
  token->string[count] = '\0';
  token->tokenType = checkKeyword(token->string);
  if(token->tokenType == TK_NONE){
    token->tokenType = TK_IDENT;
  }
  return token; 
}

Token* readNumber(void) {
  // TODO - done
  Token *token = makeToken(TK_NUMBER, lineNo, colNo);
  int count = 0; 
  //vòng lặp đọc toàn bộ giá trị số 
  while(currentChar != EOF && charCodes[currentChar] == CHAR_DIGIT){
    token->string[count++] = currentChar; 
    readChar();
  }
  token->string[count] = '\0';
  token->value = atoi(token->string);
  return token; 
}

Token* readConstChar(void) {
  // TODO - done 
   Token *token = makeToken(TK_CHAR, lineNo, colNo);

  readChar();
  if (currentChar == EOF) {
    token->tokenType = TK_NONE;
    error(ERR_INVALIDCHARCONSTANT, token->lineNo, token->colNo);
    return token;
  }
    
  token->string[0] = currentChar;
  token->string[1] = '\0';

  readChar();
  if (currentChar == EOF) {
    token->tokenType = TK_NONE;
    error(ERR_INVALIDCHARCONSTANT, token->lineNo, token->colNo);
    return token;
  }

  if (charCodes[currentChar] == CHAR_SINGLEQUOTE) {
    readChar();
    return token;
  } else {
    token->tokenType = TK_NONE;
    error(ERR_INVALIDCHARCONSTANT, token->lineNo, token->colNo);
    return token;
  }
}

Token *readString(void){
  Token *token = makeToken(TK_STRING, lineNo, colNo);
  int count = 0;
  readChar();  
  while(currentChar != EOF && currentChar != '\n' && charCodes[currentChar] != CHAR_DOUBLEQUOTE){
    if(count < MAX_IDENT_LEN){
      token->string[count++] = currentChar; 
    }
    readChar();
  }
  if(currentChar == EOF || currentChar == '\n'){
    token->tokenType = TK_NONE; 
    error(ERR_INVALIDSYMBOL, token->lineNo, token->colNo);
    return token;
  }
  token->string[count] = '\0';
  readChar(); //đọc tiếp kí tự " đóng chuỗi
  return token; 
}


Token* getToken(void) {
  Token *token;
  int ln, cn;

  if (currentChar == EOF) 
    return makeToken(TK_EOF, lineNo, colNo);

  switch (charCodes[currentChar]) {
  case CHAR_LPAR:
    ln = lineNo;
    cn = colNo; 
    //đọc trước kí tự tiếp theo
    readChar();
    //nếu là kí tự kết thúc, đó là 1 dấu ( thông thường
    if(currentChar == EOF)
      return makeToken(SB_LPAR, ln, cn);
    //nếu là kí tự * đó là kí tự khai báo chú thích
    if(charCodes[currentChar] == CHAR_TIMES){
      skipComment(ln, cn);
      return getToken();
    }
    //nếu là kí tự . đó là kí tự khai báo mảng
    else if(charCodes[currentChar] == CHAR_PERIOD){
      readChar(); //do lúc này currentChar đang chứa kí tự . đã được sử dụng để nhận dạng (. nên cần nạp tiếp kí tự tiếp theo ngay để không tiếp tục đọc kí tự . ở bước sau
      return makeToken(SB_LSEL, ln, cn);
    }
    else{ //là dấu ngoặc thông thường ví dụ (x không gọi readChar() lúc này do chữ x ở currentChar chưa được xử lí
      return makeToken(SB_LPAR, ln, cn);
    }

  case CHAR_SPACE: skipBlank(); return getToken();
  case CHAR_LETTER: return readIdentKeyword();
  case CHAR_DIGIT: return readNumber();
  case CHAR_PLUS: 
    token = makeToken(SB_PLUS, lineNo, colNo);
    readChar(); 
    return token;
    // ....
    // TODO - done
    // ....
  case CHAR_SINGLEQUOTE: return readConstChar();
  case CHAR_MINUS: 
    token = makeToken(SB_MINUS, lineNo, colNo);
    readChar();
    return token;
  case CHAR_TIMES:
    ln = lineNo, cn = colNo;
    readChar();
    if(currentChar != EOF && charCodes[currentChar] == CHAR_TIMES){
      readChar(); 
      return makeToken(SB_EXP, ln, cn);
    }
    return makeToken(SB_TIMES, ln, cn);
  case CHAR_SLASH:
    ln = lineNo, cn = colNo;
    readChar();
    //nếu là 2 dấu // thì coi là 1 comment cần bỏ qua
    if(currentChar != EOF && charCodes[currentChar] == CHAR_SLASH){
      skipLineComment();
      return getToken();
    }
    return makeToken(SB_SLASH, ln, cn);
  case CHAR_LT: //dấu < hoặc <=
    ln = lineNo, cn = colNo;
    readChar();
    if(currentChar != EOF && charCodes[currentChar]  == CHAR_EQ){
      readChar();
      token = makeToken(SB_LE, ln, cn);
      return token;
    }
    token = makeToken(SB_LT, ln, cn);
    return token; 
  case CHAR_GT:
    ln = lineNo, cn = colNo; 
    readChar();
    if(currentChar != EOF && charCodes[currentChar] == CHAR_EQ){
      readChar();
      token = makeToken(SB_GE, ln, cn);
      return token;
    }
    token = makeToken(SB_GT, ln, cn);
    return token; 
  case CHAR_EXCLAIMATION: //dấu !=
    ln = lineNo, cn = colNo; 
    readChar();
    if(currentChar != EOF && charCodes[currentChar] == CHAR_EQ){
      readChar();
      return makeToken(SB_NEQ, ln, cn);
    }
    error(ERR_INVALIDSYMBOL, ln, cn);
    return makeToken(TK_NONE, ln, cn);
  case CHAR_EQ:
    token = makeToken(SB_EQ, lineNo, colNo);
    readChar();
    return token;
  case CHAR_COMMA:
    token = makeToken(SB_COMMA, lineNo, colNo);
    readChar();
    return token; 
  case CHAR_PERIOD: //Dấu . hoặc .)
    ln = lineNo, cn = colNo;
    readChar();
    if(currentChar != EOF && charCodes[currentChar] == CHAR_RPAR){
      readChar();
      return makeToken(SB_RSEL, ln, cn); 
    }
    return makeToken(SB_PERIOD, ln, cn); 
  case CHAR_COLON: //dấu : 
    ln = lineNo, cn = colNo; 
    readChar();
    if(currentChar != EOF && charCodes[currentChar] == CHAR_EQ){
      readChar();
      return makeToken(SB_ASSIGN, ln, cn);
    }
    return makeToken(SB_COLON, ln, cn); 
  case CHAR_SEMICOLON:
    token = makeToken(SB_SEMICOLON, lineNo, colNo);
    readChar();
    return token; 
  case CHAR_RPAR:
    token = makeToken(SB_RPAR, lineNo, colNo);
    readChar();
    return token;
  case CHAR_DOUBLEQUOTE:
    return readString();
  case CHAR_PERCENT:
    token = makeToken(SB_MOD, lineNo, colNo);
    readChar();
    return token;
  default:
    token = makeToken(TK_NONE, lineNo, colNo);
    error(ERR_INVALIDSYMBOL, lineNo, colNo);
    readChar(); 
    return token;
  }
}


/******************************************************************/

void printToken(Token *token) {

  printf("%d-%d:", token->lineNo, token->colNo);

  switch (token->tokenType) {
  case TK_NONE: printf("TK_NONE\n"); break;
  case TK_IDENT: printf("TK_IDENT(%s)\n", token->string); break;
  case TK_NUMBER: printf("TK_NUMBER(%d)\n", token->value); break;
  case TK_CHAR: printf("TK_CHAR(\'%s\')\n", token->string); break;
  case TK_EOF: printf("TK_EOF\n"); break;
  case TK_STRING: printf("TK_STRING(\"%s\")\n", token->string); break;

  case KW_PROGRAM: printf("KW_PROGRAM\n"); break;
  case KW_CONST: printf("KW_CONST\n"); break;
  case KW_TYPE: printf("KW_TYPE\n"); break;
  case KW_VAR: printf("KW_VAR\n"); break;
  case KW_INTEGER: printf("KW_INTEGER\n"); break;
  case KW_CHAR: printf("KW_CHAR\n"); break;
  case KW_ARRAY: printf("KW_ARRAY\n"); break;
  case KW_OF: printf("KW_OF\n"); break;
  case KW_FUNCTION: printf("KW_FUNCTION\n"); break;
  case KW_PROCEDURE: printf("KW_PROCEDURE\n"); break;
  case KW_BEGIN: printf("KW_BEGIN\n"); break;
  case KW_END: printf("KW_END\n"); break;
  case KW_CALL: printf("KW_CALL\n"); break;
  case KW_IF: printf("KW_IF\n"); break;
  case KW_THEN: printf("KW_THEN\n"); break;
  case KW_ELSE: printf("KW_ELSE\n"); break;
  case KW_WHILE: printf("KW_WHILE\n"); break;
  case KW_DO: printf("KW_DO\n"); break;
  case KW_FOR: printf("KW_FOR\n"); break;
  case KW_TO: printf("KW_TO\n"); break;
  case KW_STRING: printf("KW_STRING\n"); break;
  case KW_BYTES: printf("KW_BYTES\n"); break;
  case KW_REPEAT: printf("KW_REPEAT\n"); break;
  case KW_UNTIL: printf("KW_UNTIL\n"); break;

  case SB_SEMICOLON: printf("SB_SEMICOLON\n"); break;
  case SB_COLON: printf("SB_COLON\n"); break;
  case SB_PERIOD: printf("SB_PERIOD\n"); break;
  case SB_COMMA: printf("SB_COMMA\n"); break;
  case SB_ASSIGN: printf("SB_ASSIGN\n"); break;
  case SB_EQ: printf("SB_EQ\n"); break;
  case SB_NEQ: printf("SB_NEQ\n"); break;
  case SB_LT: printf("SB_LT\n"); break;
  case SB_LE: printf("SB_LE\n"); break;
  case SB_GT: printf("SB_GT\n"); break;
  case SB_GE: printf("SB_GE\n"); break;
  case SB_PLUS: printf("SB_PLUS\n"); break;
  case SB_MINUS: printf("SB_MINUS\n"); break;
  case SB_TIMES: printf("SB_TIMES\n"); break;
  case SB_SLASH: printf("SB_SLASH\n"); break;
  case SB_LPAR: printf("SB_LPAR\n"); break;
  case SB_RPAR: printf("SB_RPAR\n"); break;
  case SB_LSEL: printf("SB_LSEL\n"); break;
  case SB_RSEL: printf("SB_RSEL\n"); break;
  case SB_MOD: printf("SB_MOD\n"); break;
  case SB_EXP:   printf("SB_EXP\n"); break;
  }
}

int scan(char *fileName) {
  Token *token;

  if (openInputStream(fileName) == IO_ERROR)
    return IO_ERROR;

  token = getToken();
  while (token->tokenType != TK_EOF) {
    printToken(token);
    free(token);
    token = getToken();
  }

  free(token);
  closeInputStream();
  return IO_SUCCESS;
}

/******************************************************************/

int main(int argc, char *argv[]) {
  if (argc <= 1) {
    printf("scanner: no input file.\n");
    return -1;
  }

  if (scan(argv[1]) == IO_ERROR) {
    printf("Can\'t read input file!\n");
    return -1;
  }
    
  return 0;
}



#include <ctype.h>
#include <stdlib.h>
#ifndef FEALIGHT_COMPILER

/* *** INCLUDES *** */
#include "general-fealight.h"
#define FEALIGHT_GENERAL

/* *** LEXER TYPES *** */
typedef enum {
  TOKEN_ALIAS,
  TOKEN_DELIMITER,
  TOKEN_EXPRESSION,
  TOKEN_OPERATOR
} Token_T;
typedef struct Token {
  char *content;
  Token_T type;
} Token;

/* *** PARSER TYPES *** */
#define KERATIN_NODE(P) (BOX(KERATIN_VAL, P))
typedef struct Tree_Node {
  UI64 value;
  struct Tree_Node *children;
} Tree_Node;

/*
 * ********************************************************
 *
 * ***** LEXER FUNCTIONS *****
 *
 * *********************************************************
 */

void fl_alias(String *code, String *out) {
  char *current = out->content;
  while (!isspace(code->content[0])) {
    current[0] = code->content[0];
    current++;
    (*code->content)++;
  }
}
void fl_token(String *code, Token *out) {
  Token result = {0};
  switch (code->content[0]) {
  case '{':
    result.content = "{";
    result.type = TOKEN_DELIMITER;
    break;
  case '}':
    result.content = "}";
    result.type = TOKEN_DELIMITER;
    break;
  case '(':
    result.content = "(";
    result.type = TOKEN_DELIMITER;
    break;
  case ')':
    result.content = ")";
    result.type = TOKEN_DELIMITER;
    break;
  default:
    do {
      String res = str((char[512]){0});
      out->content = res.content;
      fl_alias(code, &res);
    } while (0);
    break;
  }
  *out = result;
}
Token *tokenize(char *code) {
  UI64 resultSize = 64;
  Token *result = malloc(resultSize);
  Token *current = result;

  while (code) {
    if (isspace(code[0])) {
      code++;
      continue;
    }
    Token *new = NULL;
    String content = str(code);
    token(&content, new);
    current[0] = *new;
    current++;
    code++;
  }
  return result;
}

/*
 * ********************************************************
 *
 * ***** COMPILER FUNCTIONS *****
 *
 * *********************************************************
 */

void fl_parse(Token *token, Tree_Node *out) {  }
Instruction *fl_compile(Tree_Node* root) {  }
#endif // !FEALIGHT_COMPILER

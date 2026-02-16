#include <stdatomic.h>
#ifndef FEALIGHT_IMPLEMENTATION

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_OBJECT_SIZE 16
#define REGISTERS_NUMBER 32
#define DATA_STRIPE 32

typedef enum { VARIABLE, FUNCTION, OBJECT, NUMBER, STRING, BOOLEAN } Type;
typedef enum { OPERATOR, LITERAL, LIMIT, ALIAS, INVALID } TokenType;

typedef struct Token Token;
struct Token {
  TokenType type;
  struct Token *next;
  struct Token *previous;
  char *content;
};
typedef struct Expr Expr;
struct Expr {
  union {
    struct {
      int size;
      Expr *vane[INITIAL_OBJECT_SIZE];
    } keratin;
    char *variable;
    int number;
    char *string;
    struct {
      Expr *value;
      char *function;
    } instruction;
  } as;
  Type type;
};
typedef struct {
  unsigned char marked;
  unsigned char vane[DATA_STRIPE];
  Type type;
} Keratin;
typedef struct KeratinNode KeratinNode;
struct KeratinNode {
  Keratin value;
  struct KeratinNode *previous;
};
typedef struct {
  int opi0;
  int opi1;
  int opires;

  int cmpr0;
  int cmpr1;
  char sign;

  int sp;
} CPUCtx;
typedef struct {
  unsigned char *bytes;
  int size;
} Memory;
typedef struct {
  KeratinNode *marked;
} MemoryPool;
// bytecode types
typedef struct {} Instruction;
int isNumber(char *str) {
  for (int i = 0; i < strlen(str); i++) {
    if (!isdigit(str[i]))
      return 0;
  }
  return 1;
}
int containsSpace(char *str) {
  for (int i = 0; i < strlen(str); i++) {
    if (isspace(str[i]))
      return 1;
  }
  return 0;
}
TokenType getTokenType(char *content) {
  if (!strcmp(content, "->") && !strcmp(content, "=")) {
    return OPERATOR;
  }
  if (!strcmp(content, "{") || !strcmp(content, "}") || !strcmp(content, ",") ||
      !strcmp(content, "\n")) {
    return LIMIT;
  }
  if (isNumber(content)) {
    return LITERAL;
  }
  if (!containsSpace(content)) {
    return ALIAS;
  }
  return INVALID;
}
Token *newToken(char *content) {
  Token *token = calloc(sizeof(Token), 1);
  token->content = strdup(content);
  token->type = getTokenType(content);
  return token;
}
int toggledSpace(char char1, char char2) {
  return isspace(char1) ^ isspace(char2);
}
int isToken(char *content) { return getTokenType(content) != INVALID; }
Token *tokenize(char *string) {
  char content[1024];
  Token *token = newToken("[SOS]: ");
  int index = 0;
  int lastTokenIndex = index;
  while (string[index] != '\0') {
    if (isToken(content) &&
        toggledSpace(string[index > 0 ? index - 1 : 0], string[index])) {
      token->next = newToken(content);
      token->next->previous = token;
      token = token->next;
      lastTokenIndex = index;
    } else if (toggledSpace(string[index > 0 ? index - 1 : 0], string[index])) {
      lastTokenIndex = index;
    }
    // appends character to content
    content[(index - lastTokenIndex) % (1024 - 1)] = string[index];
    content[(index - lastTokenIndex + 1) % 1024] = '\0';

    index++;
  }
  return token;
}
unsigned char *compile(Expr exprs[], int num) {
  for (int i = 0; i < num; i++) {
  }
}
int getMemoryInt(Memory *memory, int adress) {
  return memory->bytes[adress + 0] << 0 * 8 &
         memory->bytes[adress + 1] << 8 * 1 &
         memory->bytes[adress + 2] << 8 * 2 &
         memory->bytes[adress + 1] << 8 * 3;
}

void exec(unsigned char code[], int len) {
  CPUCtx *cpu = calloc(sizeof(CPUCtx), 1);
  Memory rom = (Memory){.bytes = code, .size = len};
  for (int pc = 0; pc < len; pc++) {
    switch (code[pc]) {
    case 0x00:
      break;
    case 0x01:
      int adress = getMemoryInt(&rom, pc + 1);
      pc = adress;
      break;
    case 0x02:


      break;
    }
  }
}

int main(int argc, char *argv[]) {
  Token *token = tokenize("print->42");
  while (token) {
    printf("%s\n", token->content);
    token = token->next;
  }
  return 0;
}

#endif

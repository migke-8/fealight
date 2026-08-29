#ifndef FEALIGHT_GENERAL
// *** INCLUDES ***
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

// *** GENERAL TYPES ***
typedef enum { IPHASE_LEXER, IPHASE_COMPILER, IPHASE_EXECUTION } IPhase;
typedef unsigned long long UI64;
typedef UI64 Value;
typedef long long I64;
typedef unsigned char Byte;
typedef unsigned char Bool;
typedef struct {
  UI64 size;
  char *content;
} String;

// *** NAN-BOXING TYPES ***
#define QNAN 0x7FF8
#define NAN_BOX(T) (QNAN | T << 48)
#define BOX(T, V) (V | NAN_BOX(T))
#define BOX_VALUE(B, T) (B & ~NAN_BOX(T))
#define TYPE(V) ((V & ~QNAN) >> 48)

// *** BYTE-CODE TYPES***
typedef enum {
  HALT = 0,
  ADD,
  INC,
  DEC,
  SUB,
  MULT,
  DIV,
  MOD,
  MOV_LIT,
  EXIT,
  WRT,
  READ,
  JMP,
  JE,
  JG,
  JL,
  JNE,
  OR,
  AND,
  NOT,
  XOR,
  MOV_REG,
  PUSH_REG,
  PUSH_LIT,
  POP,
  FREE,
  ALLOC
} InstructionType;
typedef enum {
  ORA = 0, // operand register a
  ORB,     // operand register b
  SRA,     // store register a
  SRB,     // store register b
  RRA,     // result register a
  IODR,    // I/O destination register
  CSR,     // content size register
  CBR      // content beginning register
} RegisterIndex;
typedef struct {
  Value word;
  RegisterIndex registerIndex;
  InstructionType type;
} Instruction;

/*
 * ********************************************
 *
 * ***** GENERAL PURPOSE FUNCTIONS *****
 *
 * ********************************************
 */

String str(char *content) {
  return (String){.content = content, .size = strlen(content)};
}

char *phase_str(IPhase phase) {
  switch (phase) {
  case IPHASE_LEXER:
    return "lexer";
  case IPHASE_COMPILER:
    return "compiler";
  case IPHASE_EXECUTION:
    return "run-time execution";
  }
}
void *debug_alloc(UI64 number, UI64 size, char *allocName, IPhase phase) {
  void *res = calloc(number, size);
  if (res == NULL) {
    fprintf(
        stderr,
        "[ERRROR][IN PHASE: %s phase]: Memory allocation failed for: [%s].\n",
        phase_str(phase), allocName);
    return NULL;
  }
  return res;
}
#endif // !FEALIGHT_GENERAL

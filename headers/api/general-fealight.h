#ifndef FEALIGHT_GENERAL
#define FEALIGHT_GENERAL
// *** INCLUDES ***
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

// *** GENERAL TYPES ***
typedef enum { IPHASE_LEXER, IPHASE_COMPILER, IPHASE_EXECUTION } IPhase;

typedef unsigned long long UIL;
typedef UIL Value;
typedef long long IL;
typedef unsigned char Byte;
typedef unsigned char Bool;
typedef long double Float;
typedef struct {
  UIL size;
  char *content;
} String;
typedef enum {
  ERROR = 0,
  SUCCESS
} Exit_Code;
typedef struct { 
  IPhase phase;
  String message;
  Exit_Code exit_code;
} Result;

// *** BYTE-CODE TYPES***
typedef enum {
  FL_OP_HALT = 0,
  FL_OP_ADD,
  FL_OP_INC,
  FL_OP_DEC,
  FL_OP_SUB,
  FL_OP_MULT,
  FL_OP_DIV,
  FL_OP_MOD,
  FL_OP_MOV_LIT,
  FL_OP_EXIT,
  FL_OP_WRT,
  FL_OP_READ,
  FL_OP_JMP,
  FL_OP_JE,
  FL_OP_JG,
  FL_OP_JL,
  FL_OP_JNE,
  FL_OP_OR,
  FL_OP_AND,
  FL_OP_NOT,
  FL_OP_XOR,
  FL_OP_MOV_REG,
  FL_OP_PUSH_REG,
  FL_OP_PUSH_LIT,
  FL_OP_POP,
  FL_OP_FREE,
  FL_OP_ALLOC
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
void *debug_alloc(UIL number, UIL size, char *allocName, IPhase phase) {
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

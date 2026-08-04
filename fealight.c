#ifndef FEALIGHT_LANG_IMPL
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

// *** GENERAL TYPES ***
typedef unsigned long long UI64;
typedef UI64 Value;
typedef long long I64;
typedef unsigned char Byte;
typedef unsigned char Bool;
typedef char *String;

// *** NAN-BOXING TYPES ***
#define QNAN 0x7FF8
#define NAN_BOX(T) (QNAN | T << 48)
#define BOX(T, V) (V | NAN_BOX(T))
#define BOX_VALUE(B, T) (B & ~NAN_BOX(T))
#define TYPE(V) ((V & ~QNAN) >> 48)

// *** LANGUAGE TYPES ***
#define UNIT 0x0001
#define BOOL 0x0002
#define INT 0x0003
#define FLOAT 0x0004
#define STRING 0x0005
#define KERATIN 0x0006
#define FUNCTION 0x0007

#define UNIT_VAL NAN_BOX(UNIT)
#define BOOL_VAL NAN_BOX(BOOL)
#define INT_VAL NAN_BOX(INT)
#define FLOAT_VAL NAN_BOX(FLOAT)
#define STRING_VAL NAN_BOX(STRING)
#define KERATIN_VAL NAN_BOX(KERATIN)
#define FUNCTION_VAL NAN_BOX(FUNCTION)

// *** INTERPRETER TYPES ***
typedef enum { IPHASE_LEXER, IPHASE_COMPILER, IPHASE_EXECUTION } IPhase;
typedef enum { HEAP, STACK } Alloc_T;
#define STACK_SIZE 10 * 1024 * 1024

// *** LEXER TYPES ***
typedef enum {
  TOKEN_ALIAS,
  TOKEN_DELIMITER,
  TOKEN_EXPRESSION,
  TOKEN_OPERATOR
} Token_T;
typedef struct Token {
  char *content;
  Token_T type;
  struct Token *next;
} Token;

// *** PARSER TYPES ***
#define KERATIN_NODE(P) (BOX(KERATIN_VAL, P))
typedef UI64 Tree_Node;

// *** VM (VIRTUAL MACHINE) TYPES ***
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
  POP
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
typedef Byte *RAM;
typedef struct AVEM AVEM;
typedef struct Keratin Keratin;
typedef enum {
  THREAD_BOOL,
  THREAD_BYTE,
  THREAD_INT,
  THREAD_FLOAT,
  THREAD_STRING,
  THREAD_FUNCTION,
  KERATIN_THREAD
} Thread;
typedef struct {
  Thread thread;
  Value strands;
} Feather;
struct Keratin {
  Feather feather;
  Keratin *children;
};
struct AVEM {
  Value ora;       // operand register a
  Value orb;       // operand register b
  Value sra;       // store register a
  Value srb;       // store register b
  Value rra;       // result register a
  Value ip;        // instruction pointer
  Value iodr;      // I/O destination register
  Value csr;       // content size register
  Value cbr;       // content beginning register
  Value stackSize; // stack size
  Value sp;        // stack pointer
  RAM stack;       // stack (obviously)
};

/*
 * ********************************************
 *
 * ***** GENERAL PURPOSE FUNCTIONS *****
 *
 * ********************************************
 */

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

/*
 * ********************************************************
 *
 * ***** LEXER FUNCTIONS *****
 *
 * *********************************************************
 */

Byte check_nchar(char *code_str, UI64 index) {
  return code_str[index] != 0 && code_str[index + 1] != 0;
}
Byte comp_nextchar(char *codeStr, UI64 index, char c) {
  return check_nchar(codeStr, index) && codeStr[index + 1] == c;
}
Byte ncisspace(char *code_str, UI64 index) {
  return check_nchar(code_str, index) && isspace(code_str[index + 1]);
}
Token *token(Token_T t, char *content) {
  Token *res = calloc(1, sizeof(Token));
  res->content = calloc(strlen(content), sizeof(char));
  memcpy(res->content, content, strlen(content));
  res->type = t;
  return res;
}
Token *lexAlias(char *codeStr, UI64 *index) {
  UI64 end = *index;
  while (codeStr[*index] && !isspace(codeStr[*index]))
    end++;

  char content[end - *index];
  strncpy(content, codeStr + *index, end);

  *index = end;
  return token(TOKEN_ALIAS, content);
}

/*
 * ********************************************************
 *
 * ***** COMPILER FUNCTIONS *****
 *
 * *********************************************************
 */
Token_T char_check(char c) {
  if (c == ':' || c == '?' || c == '=' || c == '+' || c == '-' || c == '*' ||
      c == '/')
    return TOKEN_OPERATOR;
  else if (c == '{' || c == '}' || c == ',' || c == ' ' && c == '\n') {
    return TOKEN_DELIMITER;
  }
  return TOKEN_ALIAS;
}
Token_T string_check(String str, UI64 index, Byte str_size) {
  char tk_content[str_size];
  sprintf(tk_content, "%.2s", str + index);
  if (!strcmp("::", tk_content) || !strcmp("->", tk_content))
    return TOKEN_OPERATOR;
  return TOKEN_ALIAS;
}

String sub_str(String str, UI64 index, Byte str_size) {
  String res = calloc(str_size, sizeof(char));
  char format_spec[10];
  sprintf(format_spec, "%%.%ds", str_size);
  sprintf(res, format_spec, str + index);
  return res;
}
Instruction *compile(char *code_str) {
  // current maximum number of instructions
  UI64 index = 0;
  UI64 instsSize = 16;
  UI64 instIndex = 0;
  UI64 code_size = strlen(code_str);

  Token *first_tk = &(Token){.content = " ", 0};
  Token *curTk = first_tk;

  Instruction *res = debug_alloc(instsSize, sizeof(Instruction),
                                 "compiler instructions", IPHASE_COMPILER);
  if (!res)
    return NULL;

  // tokenize code
  while (code_str[index]) {
    char c = code_str[index];
    Token *tempTk = NULL;
    UI64 tk_size = 0;
    // exec lexer while any character exists
    if (c) {
      if (isspace(c)) {
        index++;
        continue;
      }
      // check if token ends right here
      if (ncisspace(code_str, index))
        goto _char;

      while (code_size + index + 1 < code_size &&
             !isspace(code_str[code_size + index + 1]))
        tk_size++;
      goto _string;

    _char:
      tempTk = token(char_check(c), (char[]){c, '\0'});
      goto walk_char;
    _string:
      tempTk = token(string_check(code_str, index, tk_size),
                     sub_str(code_str, index, tk_size));
      goto walk_string;
    walk_char:
      if (index <= code_size)
        index++;
      if (tempTk)
        goto append;
      continue;
    walk_string:
      if (index <= code_size) {
        if (index + tk_size > code_size)
          index = code_size;
        else
          index += tk_size;
      }
      tk_size = 0;
      if (tempTk)
        goto append;
      continue;
    append:
      curTk->next = tempTk;
      curTk = tempTk;
      continue;
    }
  }
  // parse code
  first_tk = first_tk->next;
  while (first_tk != NULL) {
    Token *next = first_tk->next;
    printf("token: %s\n", first_tk->content);
    fflush(stdout);
    if (first_tk->content[1] != '\0')
      free(first_tk->content);
    free(first_tk);
    first_tk = next;
  }
  return res;
}

/*
 * ********************************************************
 *
 * ***** VM (VIRTUAL MACHINE) FUNCTIONS *****
 *
 * *********************************************************
 */
void *vm_stack_alloc(AVEM *, Value, Alloc_T);
Keratin lang_value(AVEM *vm, Value v) {
  switch (TYPE(v)) {
  case BOOL:
    return (Keratin){.children = NULL,
                     .feather = (Feather){.thread = THREAD_BOOL,
                                          .strands = BOX_VALUE(v, TYPE(v))}};
  case INT:
    return (Keratin){.feather = (Feather){.thread = THREAD_INT,
                                          .strands = BOX_VALUE(v, TYPE(v))}};
  case FLOAT:
    return (Keratin){.feather = (Feather){.thread = THREAD_FLOAT,
                                          .strands = BOX_VALUE(v, TYPE(v))},
                     0};
  case STRING:
    return (Keratin){.feather =
                         (Feather){.thread = THREAD_STRING,
                                   .strands = (Value)(vm_stack_alloc(
                                       vm, BOX_VALUE(v, TYPE(v)), STACK))},
                     0};
  case KERATIN:
    return (Keratin){.feather =
                         (Feather){.thread = KERATIN_THREAD,
                                   .strands = (Value)(vm_stack_alloc(
                                       vm, BOX_VALUE(v, TYPE(v)), STACK))},
                     0};
  case FUNCTION:
    return (Keratin){.feather =
                         (Feather){.thread = THREAD_FUNCTION,
                                   .strands = (Value)(vm_stack_alloc(
                                       vm, BOX_VALUE(v, TYPE(v)), STACK))},
                     0};
  }
  return (Keratin){0};
}
Value align_forward(Value ptr) {
  UI64 align = 8;
  return (ptr + (align - 1)) & ~(align - 1);
}
void *vm_stack_alloc(AVEM *vm, Value alloc_size, Alloc_T hos) {
  vm->sp = align_forward(vm->sp + alloc_size);
  return vm->stack + align_forward(vm->sp - alloc_size);
}
void stack_free(AVEM *vm, void *ptr) { vm->sp = (UI64)ptr; }
void inspect_registers(AVEM vm) {
  printf("***************************\n");
  printf("operand a: %lld\n", vm.ora);
  printf("operand b: %lld\n", vm.orb);
  printf("store a: %lld\n", vm.sra);
  printf("store b: %lld\n", vm.srb);
  printf("result a: %lld\n", vm.rra);
  printf("instruction pointer: %lld\n", vm.ip);
  printf("stack pointer: %lld\n", vm.sp);
  printf("***************************\n");
}
void set_register(AVEM *cpu, RegisterIndex index, int value) {
  switch (index) {
  case ORA:
    (*cpu).ora = value;
    break;
  case ORB:
    (*cpu).orb = value;
  case RRA:
    (*cpu).rra = value;
    break;
  case SRA:
    (*cpu).sra = value;
    break;
  case SRB:
    (*cpu).srb = value;
    break;
  case CBR:
    (*cpu).cbr = value;
  case CSR:
    (*cpu).cbr = value;
  case IODR:
    (*cpu).iodr = value;
    break;
  }
}
Value popStack(AVEM *vm) {
  Value result = vm->stack[vm->stackSize - 1];
  for (int i = vm->stackSize - 1; i > 1; i--) {
    vm->stack[i + 1] = vm->stack[i];
  }
  return result;
}
void pushStack(AVEM *vm, Value value) {
  vm->stack[vm->stackSize] = value;
  vm->stackSize++;
}
Value getRegister(AVEM *cpu, RegisterIndex index) {
  switch (index) {
  case ORA:
    return cpu->ora;
  case ORB:
    return cpu->orb;
  case RRA:
    return cpu->rra;
  case SRA:
    return cpu->sra;
  case SRB:
    return cpu->srb;
  case CBR:
    return cpu->cbr;
  case CSR:
    return cpu->csr;
  case IODR:
    return cpu->iodr;
  default:
    return NAN;
  }
}

AVEM get_vm(RAM stack) { return (AVEM){0, .stack = stack}; }
void exec(Instruction insts[], Value stack_size) {
  // initialize stack
  Byte stack[stack_size];
  AVEM vm = get_vm(stack);
  int execute = 1;
  while (execute) {
    // get current instruction via instruction pointer
    Instruction inst = insts[vm.ip];
    RegisterIndex reg = inst.registerIndex;
    Value word = inst.word;
    switch (inst.type) {
    case ADD:
      set_register(&vm, RRA, getRegister(&vm, reg) + word);
      break;
    case SUB:
      set_register(&vm, RRA, getRegister(&vm, reg) - word);
      break;
    case MULT:
      set_register(&vm, RRA, getRegister(&vm, reg) * word);
      break;
    case DIV:
      set_register(&vm, RRA, getRegister(&vm, reg) / word);
      break;
    case MOD:
      set_register(&vm, RRA, getRegister(&vm, reg) % word);
      break;
    case MOV_LIT:
      set_register(&vm, reg, word);
      break;
    case MOV_REG:
      set_register(&vm, word, getRegister(&vm, reg));
      break;
    case JMP:
      vm.ip = word;
      break;
    case INC:
      set_register(&vm, reg, getRegister(&vm, reg) + word);
      break;
    case DEC:
      set_register(&vm, reg, getRegister(&vm, reg) - word);
      break;
    case JE:
      if ((signed long long)vm.rra == 0)
        vm.ip = word;
      break;
    case JG:
      if ((signed long long)vm.rra > 0)
        vm.ip = word;
      break;
    case JL:
      if ((signed long long)vm.rra < 0) {
        vm.ip = word;
      }
      break;
    case JNE:
      if ((signed long long)vm.rra != 0)
        vm.ip = word;
      break;
    case OR:
      set_register(&vm, RRA, getRegister(&vm, reg) | word);
      break;
    case AND:
      set_register(&vm, RRA, getRegister(&vm, reg) & word);
      break;
    case XOR:
      set_register(&vm, RRA, getRegister(&vm, reg) ^ word);
      break;
    case NOT:
      // inverts all bits using the "~" operator
      set_register(&vm, RRA, ~getRegister(&vm, reg));
      break;
    case EXIT:
      // stop vm
      execute = 0;
      break;
    case POP:
      set_register(&vm, reg, popStack(&vm));
      break;
    case PUSH_REG:
      pushStack(&vm, getRegister(&vm, reg));
      break;
    case PUSH_LIT:
      pushStack(&vm, word);
      break;
    default:
      printf("halt\n");
      break;
    }
    inspect_registers(vm);
    if (vm.rra == 0) {
      execute = 0;
    }
    vm.ip++;
  }
}
inline Instruction getExit() { return (Instruction){0, .type = EXIT}; }
inline Instruction mov_lit(RegisterIndex reg, Value value) {
  return (Instruction){.type = MOV_LIT, .registerIndex = reg, .word = value};
}
inline Instruction mov_reg(RegisterIndex reg, Value value) {
  return (Instruction){.type = MOV_REG, .registerIndex = reg, .word = value};
}
inline Instruction add(RegisterIndex reg, Value value) {
  return (Instruction){.type = ADD, .registerIndex = reg, .word = value};
}
inline Instruction sub(RegisterIndex reg, Value value) {
  return (Instruction){.type = SUB, .registerIndex = reg, .word = value};
}
inline Instruction inc(RegisterIndex reg, Value value) {
  return (Instruction){.type = INC, .registerIndex = reg, .word = value};
}
inline Instruction dec(RegisterIndex reg, Value value) {
  return (Instruction){
      .type = DEC, .registerIndex = reg, .word = (Value)reg << 8 * 4 | value};
}
inline Instruction je(Value value) {
  return (Instruction){.type = JE, .registerIndex = 0, .word = value};
}
inline Instruction jne(Value value) {
  return (Instruction){.type = JNE, .registerIndex = 0, .word = value};
}
inline Instruction jl(Value value) {
  return (Instruction){.type = JL, .registerIndex = 0, .word = value};
}
inline Instruction jg(Value value) {
  return (Instruction){.type = JG, .word = value};
}
Instruction jmp(Value value) {
  return (Instruction){.type = JMP, .word = value};
}
inline Instruction halt() { return (Instruction){.type = HALT, .word = 0}; }
inline Instruction pop(RegisterIndex reg) {
  return (Instruction){.type = POP, .word = 0, .registerIndex = reg};
}
inline Instruction push_reg(RegisterIndex reg) {
  return (Instruction){.type = PUSH_REG, .registerIndex = reg, .word = 0};
}
inline Instruction push_lit(Value value) {
  return (Instruction){.type = PUSH_LIT, .registerIndex = 0, .word = value};
}
#endif
int main(int argc, char *argv[]) {
  return 0;
}

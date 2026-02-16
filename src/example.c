#ifndef FEALIGHT_IMPL
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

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
  PUSH,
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
  unsigned long long word;
  InstructionType type;
} Instruction;
typedef struct {
  unsigned int ip;        // instruction pointer
  unsigned int sp;        // stack pointer
  unsigned long long ora; // operand register a
  unsigned long long orb; // operand register b
  unsigned long long sra; // store register a
  unsigned long long srb; // store register b
  unsigned long long rra; // result register a
  unsigned int iodr;      // I/O destination register
  unsigned int csr;       // content size register
  unsigned int cbr;       // content beginning register
  Instruction *stack;     // stack (obviously)
} AVEM;

void inspectRegisters(AVEM cpu) {
  printf("***************************\n");
  printf("operand a: %lld\n", cpu.ora);
  printf("operand b: %lld\n", cpu.orb);
  printf("store a: %lld\n", cpu.sra);
  printf("store b: %lld\n", cpu.srb);
  printf("result a: %lld\n", cpu.rra);
  printf("instruction pointer: %d\n", cpu.ip);
  printf("stack pointer: %d\n", cpu.sp);
  printf("***************************\n");
}
Instruction *compile(char *script) {}
void setRegister(AVEM *cpu, RegisterIndex index, int value) {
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
long long getRegister(AVEM *cpu, RegisterIndex index) {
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
AVEM getVM() {
  Instruction *stack = calloc(16, sizeof(Instruction));
  return (AVEM){0, .stack = stack};
}
void exec(Instruction insts[]) {
  int execute = 1;
  AVEM vm = getVM();
  while (execute) {
    Instruction inst = insts[vm.ip];
    int first4Bytes = inst.word >> 8 * 4;
    int second4Bytes = inst.word & 0xFFFFFFFF;
    switch (inst.type) {
    case ADD:
      setRegister(&vm, RRA, getRegister(&vm, first4Bytes) + second4Bytes);
      break;
    case SUB:
      setRegister(&vm, RRA, getRegister(&vm, first4Bytes) - second4Bytes);
      break;
    case MULT:
      setRegister(&vm, RRA, getRegister(&vm, first4Bytes) * second4Bytes);
      break;
    case DIV:
      setRegister(&vm, RRA, getRegister(&vm, first4Bytes) / second4Bytes);
      break;
    case MOD:
      setRegister(&vm, RRA, getRegister(&vm, first4Bytes) % second4Bytes);
      break;
    case MOV_LIT:
      setRegister(&vm, first4Bytes, second4Bytes);
      break;
    case MOV_REG:
      setRegister(&vm, first4Bytes, getRegister(&vm, second4Bytes));
      break;
    case JMP:
      vm.ip = second4Bytes;
      break;
    case INC:
      setRegister(&vm, first4Bytes,
                  getRegister(&vm, first4Bytes) + second4Bytes);
      break;
    case DEC:
      setRegister(&vm, first4Bytes,
                  getRegister(&vm, first4Bytes) - second4Bytes);
      break;
    case JE:
      if ((signed long long)vm.rra == 0)
        vm.ip = second4Bytes;
      break;
    case JG:
      if ((signed long long)vm.rra > 0)
        vm.ip = second4Bytes;
      break;
    case JL:
      if ((signed long long)vm.rra < 0) {
        vm.ip = second4Bytes;
      }
      break;
    case JNE:
      if ((signed long long)vm.rra != 0)
        vm.ip = second4Bytes;
      break;
    case OR:
      setRegister(&vm, RRA, getRegister(&vm, first4Bytes) | second4Bytes);
      break;
    case AND:
      setRegister(&vm, RRA, getRegister(&vm, first4Bytes) & second4Bytes);
      break;
    case XOR:
      setRegister(&vm, RRA, getRegister(&vm, first4Bytes) ^ second4Bytes);
      break;
    case NOT:
      setRegister(&vm, RRA, !getRegister(&vm, first4Bytes));
      break;
    case EXIT:
      execute = 0;
      break;
    default:
      printf("halt\n");
      break;
    }
    inspectRegisters(vm);
    if (vm.rra == 0) {
      execute = 0;
    }
    vm.ip++;
  }
}
Instruction getExit() { return (Instruction){.word = 0, .type = EXIT}; }
Instruction mov_lit(RegisterIndex reg, unsigned int value) {
  return (Instruction){.type = MOV_LIT,
                       .word = (long long)reg << 8 * 4 | value};
}
Instruction mov_reg(RegisterIndex reg, unsigned int value) {
  return (Instruction){.type = MOV_REG,
                       .word = (long long)reg << 8 * 4 | value};
}
Instruction add(RegisterIndex reg, unsigned int value) {
  return (Instruction){.type = ADD, .word = (long long)reg << 8 * 4 | value};
}
Instruction sub(RegisterIndex reg, unsigned int value) {
  return (Instruction){.type = SUB, .word = (long long)reg << 8 * 4 | value};
}
Instruction inc(RegisterIndex reg, unsigned int value) {
  return (Instruction){.type = INC, .word = (long long)reg << 8 * 4 | value};
}
Instruction dec(RegisterIndex reg, unsigned int value) {
  return (Instruction){.type = DEC, .word = (long long)reg << 8 * 4 | value};
}
Instruction je(unsigned int value) {
  return (Instruction){.type = JE, .word = value};
}
Instruction jne(unsigned int value) {
  return (Instruction){.type = JNE, .word = value};
}
Instruction jl(unsigned int value) {
  return (Instruction){.type = JL, .word = value};
}
Instruction jg(unsigned int value) {
  return (Instruction){.type = JG, .word = value};
}
Instruction jmp(unsigned int value) {
  return (Instruction){.type = JMP, .word = value};
}
Instruction halt() { return (Instruction){.type = HALT, .word = 0}; }
int main(int argc, char *argv[]) { return 0; }
#endif

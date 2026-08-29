#ifndef FEALIGHT_VM
// *** INCLUDES ***
#include "general-fealight.h"
#define FEALIGHT_GENERAL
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

// *** INTERPRETER TYPES ***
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
  Keratin *bucket;
  Bool lazy;
};
struct AVEM {
  UI64 ora;       // operand register a
  UI64 orb;       // operand register b
  UI64 sra;       // store register a
  UI64 srb;       // store register b
  UI64 rra;       // result register a
  UI64 ip;        // instruction pointer
  UI64 iodr;      // I/O destination register
  UI64 csr;       // content size register
  UI64 cbr;       // content beginning register
  UI64 stackSize; // stack size
  UI64 sp;        // stack pointer
  RAM stack;      // stack (obviously)
};

/*
 * ********************************************************
 *
 * ***** VM (VIRTUAL MACHINE) FUNCTIONS *****
 *
 * *********************************************************
 */

void *vm_stack_alloc(AVEM *, Value);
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
    return (Keratin){.feather = (Feather){.thread = THREAD_STRING,
                                          .strands = (Value)(vm_stack_alloc(
                                              vm, BOX_VALUE(v, TYPE(v))))},
                     0};
  case KERATIN:
    return (Keratin){.feather = (Feather){.thread = KERATIN_THREAD,
                                          .strands = (Value)(vm_stack_alloc(
                                              vm, BOX_VALUE(v, TYPE(v))))},
                     0};
  case FUNCTION:
    return (Keratin){.feather = (Feather){.thread = THREAD_FUNCTION,
                                          .strands = (Value)(vm_stack_alloc(
                                              vm, BOX_VALUE(v, TYPE(v))))},
                     0};
  }
  return (Keratin){0};
}
Value align_forward(Value ptr) {
  UI64 align = 8;
  return (ptr + (align - 1)) & ~(align - 1);
}
void *vm_stack_alloc(AVEM *vm, UI64 alloc_size) {
  vm->sp = align_forward(vm->sp + alloc_size);
  return vm->stack + align_forward(vm->sp - alloc_size);
}
RAM read_stack(AVEM *vm, UI64 size) { return vm->stack + vm->stackSize - size; }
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
UI64 get_register(AVEM *cpu, RegisterIndex index) {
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
      set_register(&vm, RRA, get_register(&vm, reg) + word);
      break;
    case SUB:
      set_register(&vm, RRA, get_register(&vm, reg) - word);
      break;
    case MULT:
      set_register(&vm, RRA, get_register(&vm, reg) * word);
      break;
    case DIV:
      set_register(&vm, RRA, get_register(&vm, reg) / word);
      break;
    case MOD:
      set_register(&vm, RRA, get_register(&vm, reg) % word);
      break;
    case MOV_LIT:
      set_register(&vm, reg, word);
      break;
    case MOV_REG:
      set_register(&vm, word, get_register(&vm, reg));
      break;
    case JMP:
      vm.ip = word;
      break;
    case INC:
      set_register(&vm, reg, get_register(&vm, reg) + word);
      break;
    case DEC:
      set_register(&vm, reg, get_register(&vm, reg) - word);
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
      set_register(&vm, RRA, get_register(&vm, reg) | word);
      break;
    case AND:
      set_register(&vm, RRA, get_register(&vm, reg) & word);
      break;
    case XOR:
      set_register(&vm, RRA, get_register(&vm, reg) ^ word);
      break;
    case NOT:
      // inverts all bits using the "~" operator
      set_register(&vm, RRA, ~get_register(&vm, reg));
      break;
    case EXIT:
      // stop vm
      execute = 0;
      break;
    case POP:
      set_register(&vm, reg, *read_stack(&vm, word));
      stack_free(&vm, (void *)(vm.stackSize - word));
      break;
    case PUSH_REG:
      vm_stack_alloc(&vm, get_register(&vm, reg));
      break;
    case PUSH_LIT:
      vm_stack_alloc(&vm, word);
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
Instruction make_instruction(int type, RegisterIndex registerIndex,
                             Value word) {
  Instruction i;
  i.type = type;
  i.registerIndex = registerIndex;
  i.word = word;
  return i;
}
#define getExit() make_instruction(EXIT, 0, 0)

#define mov_lit(reg, value) make_instruction(MOV_LIT, (reg), (value))
#define mov_reg(reg, value) make_instruction(MOV_REG, (reg), (value))

#define add(reg, value) make_instruction(ADD, (reg), (value))
#define sub(reg, value) make_instruction(SUB, (reg), (value))
#define inc(reg, value) make_instruction(INC, (reg), (value))

#define dec(reg, value)                                                        \
  make_instruction(DEC, (reg), ((Value)(reg) << 8 * 4 | (value)))

#define je(value) make_instruction(JE, 0, (value))
#define jne(value) make_instruction(JNE, 0, (value))
#define jl(value) make_instruction(JL, 0, (value))
#define jg(value) make_instruction(JG, 0, (value))
#define jmp(value) make_instruction(JMP, 0, (value))

#define halt() make_instruction(HALT, 0, 0)

#define pop(reg) make_instruction(POP, (reg), 0)
#define push_reg(reg) make_instruction(PUSH_REG, (reg), 0)
#define push_lit(value) make_instruction(PUSH_LIT, 0, (value))
#endif // !FEALIGHT_VM

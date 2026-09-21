#ifndef FEALIGHT_VM
/* *** INCLUDES *** */
#include <math.h>
#include "./general-fealight.h"
#include "./runtime-fealight.h"
#include <stdlib.h>
/* *** INTERPRETER TYPES *** */
#define BASE_HEAP_MULT 1.5
typedef Byte *RAM;
typedef struct AVEM AVEM;
struct AVEM {
  UIL ora;       /* operand register a */
  UIL orb;       /* operand register b */
  UIL sra;       /* store register a */
  UIL srb;       /* store register b */
  UIL rra;       /* result register a */
  UIL ip;        /* instruction pointer */
  UIL iodr;      /* I/O destination register */
  UIL csr;       /* content size register */
  UIL cbr;       /* content beginning register */
  UIL stackSize; /* stack size */
  UIL sp;        /* stack pointer */
  RAM stack;     /* stack (obviously) */
};

/*
 * ********************************************************
 *
 * ***** VM (VIRTUAL MACHINE) FUNCTIONS *****
 *
 * *********************************************************
 */

UIL align_forward(Value ptr) {
  UIL align = 8;
  return (ptr + (align - 1)) & ~(align - 1);
}
void *vm_stack_alloc(AVEM *vm, UIL alloc_size) {
  vm->sp = align_forward(vm->sp + alloc_size);
  return vm->stack + align_forward(vm->sp - alloc_size);
}
RAM read_stack(AVEM *vm, UIL size) { return vm->stack + vm->stackSize - size; }
void stack_free(AVEM *vm, void *ptr) { vm->sp = (UIL)ptr; }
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
UIL get_register(AVEM *cpu, RegisterIndex index) {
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

AVEM init_vm(RAM stack) {
  return (AVEM){0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, stack};
}
/* heap is the start of the alloc array */
Keratin *heap_alloc(Keratin *heap, Keratin *oldAddress, UIL heapSize) {
  UIL currentAddress = heap - oldAddress;
  UIL timesTried = 0;
  while (currentAddress < (UIL)heap) {
    /* if is full */
    if (timesTried >= heapSize) {
      /* break and resize after every try */
      currentAddress = heapSize;
      heapSize = heapSize * 1.5;
      heap = calloc(heapSize, sizeof(Keratin));
      break;
    }
    /* if is null (else if case) */
    if (heap + currentAddress) {
      timesTried++;
      currentAddress = (currentAddress + 1) % heapSize;
    }
    /* break after no null space found (else case) */
    break;
  }
  heap[currentAddress] = keratin();
  return currentAddress + heap;
}
Result exec(Instruction insts[], UIL stack_size) {
  /* initialize stack */
  Byte stack[stack_size];
  AVEM vm = init_vm(stack);
  UIL heapSize = 16;
  Keratin *heap = calloc(heapSize, sizeof(Keratin));
  Keratin *currentHeapAddress = heap;
  int execute = 1;
  while (execute) {
    /* get current instruction via instruction pointer */
    Instruction inst = insts[vm.ip];
    RegisterIndex reg = inst.registerIndex;
    Value word = inst.word;
    switch (inst.type) {
    case FL_OP_ADD:
      set_register(&vm, RRA, get_register(&vm, reg) + word);
      break;
    case FL_OP_SUB:
      set_register(&vm, RRA, get_register(&vm, reg) - word);
      break;
    case FL_OP_MULT:
      set_register(&vm, RRA, get_register(&vm, reg) * word);
      break;
    case FL_OP_DIV:
      set_register(&vm, RRA, get_register(&vm, reg) / word);
      break;
    case FL_OP_MOD:
      set_register(&vm, RRA, get_register(&vm, reg) % word);
      break;
    case FL_OP_MOV_LIT:
      set_register(&vm, reg, word);
      break;
    case FL_OP_MOV_REG:
      set_register(&vm, word, get_register(&vm, reg));
      break;
    case FL_OP_JMP:
      vm.ip = word;
      break;
    case FL_OP_INC:
      set_register(&vm, reg, get_register(&vm, reg) + word);
      break;
    case FL_OP_DEC:
      set_register(&vm, reg, get_register(&vm, reg) - word);
      break;
    case FL_OP_JE:
      if ((signed long long)vm.rra == 0)
        vm.ip = word;
      break;
    case FL_OP_JG:
      if ((signed long long)vm.rra > 0)
        vm.ip = word;
      break;
    case FL_OP_JL:
      if ((signed long long)vm.rra < 0) {
        vm.ip = word;
      }
      break;
    case FL_OP_JNE:
      if ((signed long long)vm.rra != 0)
        vm.ip = word;
      break;
    case FL_OP_OR:
      set_register(&vm, RRA, get_register(&vm, reg) | word);
      break;
    case FL_OP_AND:
      set_register(&vm, RRA, get_register(&vm, reg) & word);
      break;
    case FL_OP_XOR:
      set_register(&vm, RRA, get_register(&vm, reg) ^ word);
      break;
    case FL_OP_NOT:
      /* inverts all bits using the "~" operator */
      set_register(&vm, RRA, ~get_register(&vm, reg));
      break;
    case FL_OP_EXIT:
      // stop vm
      execute = 0;
      break;
    case FL_OP_POP:
      set_register(&vm, reg, *read_stack(&vm, word));
      stack_free(&vm, (void *)(vm.stackSize - word));
      break;
    case FL_OP_PUSH_REG:
      vm_stack_alloc(&vm, get_register(&vm, reg));
      break;
    case FL_OP_PUSH_LIT:
      vm_stack_alloc(&vm, word);
      break;
    case FL_OP_FREE:
      do {

      } while (0);
      break;
    case FL_OP_ALLOC:
      do {
        UIL *stackAddress = vm_stack_alloc(&vm, sizeof(UIL));
        Keratin *heapAddress = heap_alloc(heap, currentHeapAddress, heapSize);
        heapSize = (UIL)(heapAddress - 1) * BASE_HEAP_MULT;
        currentHeapAddress = heapAddress;
      } while (0);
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
Instruction make_instruction(int type, RegisterIndex registerIndex,
                             Value word) {
  Instruction i;
  i.type = type;
  i.registerIndex = registerIndex;
  i.word = word;
  return i;
}
#define getExit() make_instruction(FL_OP_EXIT, 0, 0)

#define mov_lit(reg, value) make_instruction(FL_OP_MOV_LIT, (reg), (value))
#define mov_reg(reg, value) make_instruction(FL_OP_MOV_REG, (reg), (value))

#define add(reg, value) make_instruction(FL_OP_ADD, (reg), (value))
#define sub(reg, value) make_instruction(FL_OP_SUB, (reg), (value))
#define inc(reg, value) make_instruction(FL_OP_INC, (reg), (value))

#define dec(reg, value)                                                        \
  make_instruction(FL_OP_DEC, (reg), ((Value)(reg) << 8 * 4 | (value)))

#define je(value) make_instruction(FL_OP_JE, 0, (value))
#define jne(value) make_instruction(FL_OP_JNE, 0, (value))
#define jl(value) make_instruction(FL_OP_JL, 0, (value))
#define jg(value) make_instruction(FL_OP_JG, 0, (value))
#define jmp(value) make_instruction(FL_OP_JMP, 0, (value))

#define halt() make_instruction(FL_OP_HALT, 0, 0)

#define pop(reg) make_instruction(FL_OP_POP, (reg), 0)
#define push_reg(reg) make_instruction(FL_OP_PUSH_REG, (reg), 0)
#define push_lit(value) make_instruction(FL_OP_PUSH_LIT, 0, (value))
#endif // !FEALIGHT_VM

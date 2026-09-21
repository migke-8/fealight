#include "./headers/api/compiler-fealight.h"
#include <headers/api/general-fealight.h>
#define FEALIGHT_COMPILER
#include "./headers/api/vm-fealight.h"
#define FEALIGHT_VM
#include "./headers/impl.h"
unsigned char *fl_compile_string(char *code) {}
int fl_eval_bytes(unsigned char *bytes) {
  Instruction * instructions = fl_translate_instructions(bytes);
  Result res = exec(instructions, 2 * 1024 * 1024);
  return res.exit_code;
}
void fl_check_result(int res) {}


static FL_Instruction *fl_translate_instructions(unsigned char * bytes, FL_Encoding) {

  while () {
  
  }
}

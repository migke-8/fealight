#ifndef FEALIGHT_IMPL
#define FEALIGHT_IMPL
#include "./api/general-fealight.h"
int fl_eval_bytes(unsigned char *);
unsigned char *fl_compile_string(char *);
void fl_check_result(int);

static Instruction *fl_translate_instructions(unsigned char *);
#endif // !FEALIGHT_IMPL

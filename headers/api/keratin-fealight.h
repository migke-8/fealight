#ifndef FEALIGHT_KERATIN
/* *** INCLUDES *** */
#include "./general-fealight.h"
/* *** TYPES *** */
/*
 * this should not be used directly by the programmer, please see run-time implementation 
 */
typedef struct Hash _Hash;
typedef struct Keratin _Keratin;
typedef struct Feather _Feather;
struct Feather {
  enum {
    FL_STRAND_BOOL,
    FL_STRAND_INT,
    FL_STRAND_FLOAT,
    FL_STRAND_STRING,
    FL_STRAND_KERATIN
  } strands;
  union {
    Bool bool;
    UIL integer;
    Float dotted_number;
    String string;
    _Keratin *keratin;
  } thread;
};
struct Keratin {
  Value feather;
  Bool lazy;
  _Keratin *array;
  UIL array_size;
  _Hash *table;
  _Hash *bucket;
};
struct Hash {
  String key;
  _Keratin *value;
  _Hash *next;
};

/* *** ROUTINES *** */
struct Keratin fl_value(Value v, Bool lazy) {
  return (struct Keratin){v, lazy, NULL, NULL, NULL};
}
#endif // !FEALIGHT_64BIT_KERATIN

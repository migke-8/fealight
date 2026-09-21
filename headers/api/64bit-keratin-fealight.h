#ifndef FEALIGHT_64BIT_KERATIN
/* *** INCLUDES *** */
#include "./general-fealight.h"

/* *** NAN-BOXING TYPES *** */
#define QNAN 0x7FF8
#define NAN_BOX(T) (QNAN | T << 48)
#define BOX(T, V) (V | NAN_BOX(T))
#define BOX_VALUE(B, T) (B & ~NAN_BOX(T))
#define TYPE(V) ((V & ~QNAN) >> 48)

/* *** NORMAL TYPES *** */
typedef struct Hash _Hash;
struct Keratin {
  Value feather;
  Bool lazy;
  struct Keratin *array;
  UIL array_size;
  _Hash *table;
  _Hash *bucket;
};
struct Hash {
  String key;
  struct Keratin *value;
  struct Hash *next;
};
#endif // !FEALIGHT_64BIT_KERATIN

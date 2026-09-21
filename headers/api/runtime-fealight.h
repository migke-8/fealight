#ifndef FEALIGHT_RUNTIME
#define FEALIGHT_RUNTIME

#ifdef FEALIGHT_64BIT
#include "./64bit-keratin-fealight.h"
typedef struct Keratin Keratin;
typedef _Hash Hash;
Keratin keratin() {
  // TODO implement 64 bits keratin
  return (Keratin){};
}
#else

#include "./keratin-fealight.h"
typedef _Feather Feather;
typedef struct Keratin Keratin;
typedef _Hash Hash;
Keratin keratin() {
  // TODO implement undefined cell size keratin
  return (Keratin){};
}
#endif // FEALIGHT_64BIT

#endif // !FEALIGHT_RUNTIME

#pragma once
#include "recomp.h"
#ifdef __cplusplus
extern "C" {
#endif
void ppzero(uint8_t*,recomp_context*);
void pp_pak_mask(uint8_t*,recomp_context*);
void pp_no_pak(uint8_t*,recomp_context*);
#define GUARD(name,addr) void name(uint8_t*,recomp_context*);
#include "guards.inc"
#undef GUARD
#ifdef __cplusplus
}
#endif

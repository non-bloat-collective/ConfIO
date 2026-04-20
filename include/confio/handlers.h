#ifndef CONFIO_HANDLERS_H
#define CONFIO_HANDLERS_H

#include "confio.h"

#include <stdint.h>

// Convenience macro for ConfIO_SetHandlers
#define CONFIO_HANDLERS(TYPE, VAR) ConfIO_Setter_##TYPE, &VAR, ConfIO_Getter_##TYPE, &VAR

// char, short, int, long, long long
ConfIO_SetterFunc ConfIO_Setter_C, ConfIO_Setter_SI, ConfIO_Setter_I, ConfIO_Setter_LI, ConfIO_Setter_LLI;
ConfIO_GetterFunc ConfIO_Getter_C, ConfIO_Getter_SI, ConfIO_Getter_I, ConfIO_Getter_LI, ConfIO_Getter_LLI;

// unsigned char, short unsigned, unsigned, long unsigned, long long unsigned
ConfIO_SetterFunc ConfIO_Setter_UC, ConfIO_Setter_SU, ConfIO_Setter_U, ConfIO_Setter_LU, ConfIO_Setter_LLU;
ConfIO_GetterFunc ConfIO_Getter_UC, ConfIO_Getter_SU, ConfIO_Getter_U, ConfIO_Getter_LU, ConfIO_Getter_LLU;

// float, double, long double
ConfIO_SetterFunc ConfIO_Setter_F, ConfIO_Setter_D, ConfIO_Setter_LD;
ConfIO_GetterFunc ConfIO_Getter_F, ConfIO_Getter_D, ConfIO_Getter_LD;

// int8_t, int16_t, int32_t, int64_t
ConfIO_SetterFunc ConfIO_Setter_I8, ConfIO_Setter_I16, ConfIO_Setter_I32, ConfIO_Setter_I64;
ConfIO_GetterFunc ConfIO_Getter_I8, ConfIO_Getter_I16, ConfIO_Getter_I32, ConfIO_Getter_I64;

// uint8_t, uint16_t, uint32_t, uint64_t
ConfIO_SetterFunc ConfIO_Setter_U8, ConfIO_Setter_U16, ConfIO_Setter_U32, ConfIO_Setter_U64;
ConfIO_GetterFunc ConfIO_Getter_U8, ConfIO_Getter_U16, ConfIO_Getter_U32, ConfIO_Getter_U64;

#endif

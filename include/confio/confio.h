#ifndef CONFIO_H
#define CONFIO_H

#include <stdio.h> /* TODO: 'NO_STDIO' option */
#include <stdbool.h>

#include "version.h"

// Get the version (useless for static linking, slightly useful for dynamic linking)
// - returns a pointer to {major, minor, patch}
const unsigned* ConfIO_GetVersion(void);

// Called when a var is being read in
// - return false to indicate an error
typedef bool ConfIO_ReadVarFunc(void* ctx, const char* val, size_t len);
typedef ConfIO_ReadVarFunc* ConfIO_ReadVar;
// Called when a var is being written out
// - *len is initialized to -1 which indicates that strlen() should be called on the return value if it is non-NULL
// - return NULL to indicate an error
typedef const char* ConfIO_WriteVarFunc(void* ctx, size_t* len);
typedef ConfIO_WriteVarFunc* ConfIO_WriteVar;

typedef struct ConfIO ConfIO;

ConfIO* ConfIO_New(void);
void ConfIO_Del(ConfIO*);

// Set the handlers for a variable
// - if 'sectLen' is -1, use strlen() to get the length of 'sect'
// - if 'varLen' is -1, use strlen() to get the length of 'var'
bool ConfIO_SetHandlers(
	ConfIO*, char* sect, size_t sectLen, char* var, size_t varLen,
	ConfIO_ReadVar, void* readVarCtx, ConfIO_WriteVar, void* writeVarCtx
);

// Read in a file
bool ConfIO_ReadFile(ConfIO*, FILE*);
// Write out a file
bool ConfIO_WriteFile(ConfIO*, FILE*);
// TODO: ReadStream and WriteStream

// Set a variable by calling its ReadVar handler
// - if 'sectLen' is -1, use strlen() to get the length of 'sect'
// - if 'varLen' is -1, use strlen() to get the length of 'var'
// - returns false if no ReadVar handler is set, or the handler indicates an error
bool ConfIO_SetVar(ConfIO*, char* sect, size_t sectLen, char* var, size_t varLen, const char* val, size_t valLen);
// Get a variable by calling its WriteVar handler
// - 'valLen' can be NULL if you do not want strlen() to be called if the handler outputs a 'len' of -1
// - returns NULL if no WriteVar handler is set, or the handler indicates an error
const char* ConfIO_GetVar(ConfIO*, char* sect, size_t sectLen, char* var, size_t varLen, size_t* valLen);

#ifndef CONFIO_NO_DEFAULT_HANDLERS
	// Includes the default ConfIO_{Read|Write}Var_... handlers
	#include "handlers.h"
#endif

#endif

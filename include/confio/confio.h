#ifndef CONFIO_H
#define CONFIO_H

#include <stddef.h>

#include "version.h"

typedef struct ConfIO ConfIO;

typedef unsigned ConfIO_Bool;
typedef unsigned char ConfIO_SmallBool;

// Called when a var is being read in or set
// - Return false to indicate an error
typedef ConfIO_Bool ConfIO_SetterFunc(void* ctx, size_t len, const char* val);
typedef ConfIO_SetterFunc* ConfIO_Setter;
// Called when a var is being written out or queried
// - *len is initialized to -1 which indicates that strlen() should be called on the return value if it is non-NULL
// - Return NULL to indicate an error
typedef const char* ConfIO_GetterFunc(void* ctx, size_t* len);
typedef ConfIO_GetterFunc* ConfIO_Getter;

// Callback to read config file text
// - Return the amount read, 0 when done, or -1 on error
typedef size_t (*ConfIO_Reader)(void* ctx, size_t len, void* data);
// Callback to write config file text
// - Return the amount written, or -1 on error
typedef size_t (*ConfIO_Writer)(void* ctx, size_t len, const void* data);

// Get the version (useless for static linking, slightly useful for dynamic linking)
// - Returns a pointer to {major, minor, patch}
const unsigned* ConfIO_GetVersion(void);

// Create a ConfIO context
// - Returns NULL on failure
ConfIO* ConfIO_New(void);
// Destroy a ConfIO context
void ConfIO_Del(ConfIO*);

// Set the handlers for a variable
// - If 'sectLen' is -1, use strlen() to get the length of 'sect'
// - If 'varLen' is -1, use strlen() to get the length of 'var'
// - NULL can be given for 'setter' and 'getter' to assign none
ConfIO_Bool ConfIO_SetHandlers(
	ConfIO*,
	size_t sectLen, char* sect, size_t varLen, char* var,
	ConfIO_Setter setter, void* setterCtx, ConfIO_Getter getter, void* getterCtx
);

// Read in a config
ConfIO_Bool ConfIO_ReadConfig(ConfIO*, ConfIO_Reader, void* ctx);
// Write out a config
ConfIO_Bool ConfIO_WriteConfig(ConfIO*, ConfIO_Writer, void* ctx);
#ifndef CONFIO_NO_STDIO
    // Read in a config file (wrapper around ReadConfig)
    ConfIO_Bool ConfIO_ReadFile(ConfIO*, const char* path);
    // Write out a config file (wrapper around WriteConfig)
    ConfIO_Bool ConfIO_WriteFile(ConfIO*, const char* path);
#endif

// Set a variable by calling its setter
// - If 'sectLen' is -1, use strlen() to get the length of 'sect'
// - If 'varLen' is -1, use strlen() to get the length of 'var'
// - Returns false if no setter is assigned, or the handler indicates an error
ConfIO_Bool ConfIO_SetVar(ConfIO*, size_t sectLen, char* sect, size_t varLen, char* var, size_t valLen, const char* val);
// Get a variable by calling its getter
// - 'valLen' can be NULL if you do not want strlen() to be called if the handler outputs a 'len' of -1
// - Returns NULL if no getter is assigned, or the handler indicates an error
const char* ConfIO_GetVar(ConfIO*, size_t sectLen, char* sect, size_t varLen, char* var, size_t* valLen);

#ifndef CONFIO_NO_DEFAULT_HANDLERS
	// Includes the default ConfIO_{Read|Write}Var_... handlers
	#include "handlers.h"
#endif

#endif

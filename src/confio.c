#include <confio/confio.h>

#include <stdint.h>

#include "vlb.h"

typedef struct {
    char* name;
    size_t nameLen;
    uint32_t nameCrc;
    ConfIO_Setter setter;
    void* setterCtx;
    ConfIO_Getter getter;
    void* getterCtx;
} ConfIO_VarData;
typedef struct {
    char* name;
    size_t nameLen;
    uint32_t nameCrc;
    struct VLB(ConfIO_VarData) vars;
} ConfIO_SectData;
struct ConfIO {
    struct VLB(ConfIO_SectData) sects;
};

const unsigned* ConfIO_GetVersion(void) {
	static const unsigned ver[3] = {
		CONFIO_VER_MAJOR,
		CONFIO_VER_MINOR,
		CONFIO_VER_PATCH
	};
	return ver;
}

ConfIO* ConfIO_New(void) {
    #if 1 /* Fast */
        return calloc(1, sizeof(ConfIO));
    #else /* Proper (for if there are fields in the state that need to be init to a non-zero value) */
        ConfIO* state = malloc(sizeof(*state));
        if (!state) return NULL;
        VLB_ZINIT(state->sects);
        return state;
    #endif
}
void ConfIO_Del(ConfIO* state) {
    for (size_t secti = 0; secti < state->sects.len; ++secti) {
        ConfIO_SectData* sect = &state->sects.data[secti];
        for (size_t vari = 0; vari < sect->vars.len; ++vari) {
            ConfIO_VarData* var = &sect->vars.data[vari];
            free(var->name);
        }
        free(sect->name);
        VLB_FREE(sect->vars);
    }
    VLB_FREE(state->sects);
}

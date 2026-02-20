#include <confio/confio.h>

const unsigned* ConfIO_GetVersion(void) {
	static const unsigned ver[3] = {
		CONFIO_VER_MAJOR,
		CONFIO_VER_MINOR,
		CONFIO_VER_PATCH
	};
	return ver;
}

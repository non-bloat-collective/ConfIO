#define H_STATUSPREFIX "    " TESTNAME ": "
#include "../harness.h"

#include <confio/confio.h>

#include <stdio.h>

H_TEST(version, "Example (check if version matches)",
	const unsigned* ver = ConfIO_GetVersion();
	if (!ver) H_FAIL();

	if (ver[0] != CONFIO_VER_MAJOR) H_FAILEX("Major %u != %u", ver[0], CONFIO_VER_MAJOR);
	if (ver[1] != CONFIO_VER_MINOR) H_FAILEX("Minor %u != %u", ver[1], CONFIO_VER_MINOR);
	if (ver[2] != CONFIO_VER_PATCH) H_FAILEX("Patch %u != %u", ver[2], CONFIO_VER_PATCH);

	// H_PASS() is implied
)

int main() {
	if (!H_DOTEST(version)) return 1;
	return 0;
}

#ifndef NB_HARNESS_H
#define NB_HARNESS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

#define H__STR_EVAL(VAL) #VAL
#define H__STR(VAL) H__STR_EVAL(VAL)

#ifndef H_STATUSPREFIX
	#define H_STATUSPREFIX ""
#endif

#define H_TEST(H__NAME, H__FANCYNAME, ...) static bool H__TEST_##H__NAME(void* H_USERDATA) { \
	/* silence "unused parameter" warning */ \
	(void)H_USERDATA; \
	\
	/* internal defs */ \
	unsigned H__FAILLINE; \
	\
	/* user-facing defs */ \
	static const char* H_NAME = (H__FANCYNAME) ? H__FANCYNAME : H__STR(H__NAME); \
	\
	printf("%sRunning test \"%s\"...", (H_STATUSPREFIX), H_NAME); \
	fflush(stdout); \
	static const unsigned H__FIRSTLINE = __LINE__; \
	{__VA_ARGS__} \
	\
	H__PASS: \
	puts(" PASS"); \
	return true; \
	\
	H__FAIL: \
	printf(" FAIL on line %u (%s:%u)\n", H__FAILLINE - H__FIRSTLINE, __FILE__, H__FAILLINE); \
	return false; \
	\
	/* silence "unused label" warnings */ \
	goto H__PASS;\
	goto H__FAIL;\
}

#define H_PASS() do { \
	goto H_PASS; \
} while (0)
#define H_FAIL() do { \
	H__FAILLINE = __LINE__; \
	goto H__FAIL; \
} while (0)
#define H_PASSEX(...) do { \
	fputs(" PASS: ", stdout); \
	printf(__VA_ARGS__); \
	putchar('\n'); \
	return true; \
} while (0)
#define H_FAILEX(...) do { \
	H__FAILLINE = __LINE__; \
	printf(" FAIL on line %u (%s:%u): ", H__FAILLINE - H__FIRSTLINE, __FILE__, H__FAILLINE); \
	printf(__VA_ARGS__); \
	putchar('\n'); \
	return false; \
} while (0)

#define H_DOTEST(NAME) H__TEST_##NAME(NULL)
#define H_DOTESTEX(NAME, USERDATA) H__TEST_##NAME((USERDATA))

#endif

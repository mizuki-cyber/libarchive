/*
 * SPDX-License-Identifier: BSD-2-Clause
 *
 * Copyright (c) 2023 Adrian Vovk
 * All rights reserved.
 */
#include "test.h"

/* Test that the glob works */
DEFINE_TEST(test_glob)
{
#ifdef HAVE_LIBZ
	const char *reffile = "test_basic.zip";
	int r;

	extract_reference_file(reffile);
	r = systemf("%s %s test_*/[ab] >test.out 2>test.err", testprog, reffile);
	assertEqualInt(0, r);
	assertNonEmptyFile("test.out");
	assertEmptyFile("test.err");

	assertTextFileContents("contents a\n", "test_basic/a");
	assertTextFileContents("contents b\n", "test_basic/b");
	assertFileNotExists("test_basic/c");
	assertFileNotExists("test_basic/CAPS");
#else
	skipping("zlib not available");
#endif
}

/* The list and test modes used to ignore the patterns entirely. */
DEFINE_TEST(test_glob_list)
{
#ifdef HAVE_LIBZ
	const char *reffile = "test_basic.zip";
	char *p;
	size_t s;
	int r;

	extract_reference_file(reffile);
	r = systemf("%s -l %s test_basic/a >test.out 2>test.err",
	    testprog, reffile);
	assertEqualInt(0, r);
	assertEmptyFile("test.err");
	p = slurpfile(&s, "test.out");
	assert(p != NULL);
	if (p != NULL) {
		assert(strstr(p, "test_basic/a") != NULL);
		assert(strstr(p, "test_basic/b") == NULL);
		assert(strstr(p, "1 file") != NULL);
		free(p);
	}

	r = systemf("%s -l %s -x test_basic/a >test.out 2>test.err",
	    testprog, reffile);
	assertEqualInt(0, r);
	p = slurpfile(&s, "test.out");
	assert(p != NULL);
	if (p != NULL) {
		assert(strstr(p, "test_basic/a") == NULL);
		assert(strstr(p, "test_basic/b") != NULL);
		free(p);
	}

	r = systemf("%s -Z1 %s 'test_basic/[ab]' >test.out 2>test.err",
	    testprog, reffile);
	assertEqualInt(0, r);
	assertTextFileContents("test_basic/a\ntest_basic/b\n", "test.out");

	r = systemf("%s -t %s test_basic/a >test.out 2>test.err",
	    testprog, reffile);
	assertEqualInt(0, r);
	p = slurpfile(&s, "test.out");
	assert(p != NULL);
	if (p != NULL) {
		assert(strstr(p, "testing: test_basic/a") != NULL);
		assert(strstr(p, "testing: test_basic/b") == NULL);
		free(p);
	}
#else
	skipping("zlib not available");
#endif
}

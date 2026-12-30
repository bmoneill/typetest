/*
 * test.c: Tests for typetest. Includes typetest.c directly to get at its
 * static functions.
 * usage: make test
 */

#define main typetest_main
#include "typetest.c"
#undef main

#define CHECK(cond) check((cond), #cond, __LINE__)

static void check(int, const char *, int);
static int run(const char *, const char *, result_t *);
static void test_time(void);
static void test_compare(void);
static void test_replication(void);

static int failures = 0;

int main(void) {
	/* hide the prompts */
	if (freopen("/dev/null", "w", stdout) == NULL) {
		perror("/dev/null");
		return EXIT_FAILURE;
	}

	test_time();
	test_compare();
	test_replication();

	if (failures > 0) {
		fprintf(stderr, "%d checks failed\n", failures);
		return EXIT_FAILURE;
	}
	fprintf(stderr, "all tests passed\n");
	return EXIT_SUCCESS;
}

/**
 * @brief report a check if it failed.
 *
 * @param ok result of the check
 * @param text source of the check
 * @param line line number of the check
 */
static void check(int ok, const char *text, int line) {
	if (!ok) {
		fprintf(stderr, "test.c:%d: failed: %s\n", line, text);
		failures++;
	}
}

/**
 * @brief run the typing test on strings instead of files.
 *
 * @param source contents of the file to replicate
 * @param input everything the user types
 * @param r result_t to store results in
 * @return number of lines prompted for
 */
static int run(const char *source, const char *input, result_t *r) {
	FILE *fp = tmpfile(), *in = tmpfile();
	int lines;

	if (fp == NULL || in == NULL) {
		perror("tmpfile");
		exit(EXIT_FAILURE);
	}
	fputs(source, fp);
	fputs(input, in);
	rewind(fp);
	rewind(in);

	*r = (result_t){0};
	lines = replication_test(fp, in, r);
	fclose(fp);
	fclose(in);
	return lines;
}

static void test_time(void) {
	struct timespec start = {1, 900000000}, stop = {2, 100000000};

	/* crosses a second, with fewer nanoseconds at the end */
	CHECK(elapsed_time(&start, &stop) == 200000);
	stop.tv_sec = 7;
	CHECK(elapsed_time(&start, &stop) == 5200000);
	CHECK(elapsed_time(&start, &start) == 0);

	/* 100 characters and 20 words in 30 seconds */
	CHECK(per_minute(100, 30000000) == 200);
	CHECK(per_minute(20, 30000000) == 40);
	CHECK(per_minute(0, 30000000) == 0);
	CHECK(per_minute(100, 0) == 0);
}

static void test_compare(void) {
	result_t r = {0};

	compare_line("the cat", 7, "the cat", 7, &r);
	CHECK(r.mistakes == 0 && r.charCount == 6 && r.wordCount == 2);

	/* results add up over lines */
	compare_line("the cat", 7, "thx cat", 7, &r);
	CHECK(r.mistakes == 1 && r.charCount == 12 && r.wordCount == 4);

	/* short, long and blank lines */
	r = (result_t){0};
	compare_line("the cat", 7, "the", 3, &r);
	CHECK(r.mistakes == 4 && r.charCount == 3 && r.wordCount == 1);
	r = (result_t){0};
	compare_line("the cat", 3, "the cat", 7, &r);
	CHECK(r.mistakes == 4 && r.charCount == 6 && r.wordCount == 2);
	r = (result_t){0};
	compare_line("", 0, "", 0, &r);
	CHECK(r.mistakes == 0 && r.charCount == 0 && r.wordCount == 0);

	/* extra whitespace doesn't make extra words */
	compare_line(" a  b\tc ", 8, " a  b\tc ", 8, &r);
	CHECK(r.mistakes == 0 && r.charCount == 3 && r.wordCount == 3);
}

static void test_replication(void) {
	result_t r;

	CHECK(run("the cat\nsat\n", "the cat\nsat\n", &r) == 2);
	CHECK(r.mistakes == 0 && r.charCount == 9 && r.wordCount == 3);
	CHECK(r.totalTime >= 0);

	/* a short or long line doesn't affect the next one */
	CHECK(run("the cat\nsat\n", "the\nsat\n", &r) == 2);
	CHECK(r.mistakes == 4 && r.charCount == 6 && r.wordCount == 2);
	CHECK(run("the\nsat\n", "the cat\nsat\n", &r) == 2);
	CHECK(r.mistakes == 4 && r.charCount == 9 && r.wordCount == 3);

	/* input ends before anything, between lines, and in a line */
	CHECK(run("the cat\nsat\n", "", &r) == 1);
	CHECK(r.mistakes == 0 && r.charCount == 0 && r.wordCount == 0);
	CHECK(run("the cat\nsat\non\n", "the cat\n", &r) == 2);
	CHECK(r.mistakes == 0 && r.charCount == 6 && r.wordCount == 2);
	CHECK(run("the cat\nsat\n", "thx c", &r) == 1);
	CHECK(r.mistakes == 1 && r.charCount == 4 && r.wordCount == 2);

	/* line endings */
	CHECK(run("the\r\ncat", "the\ncat\n", &r) == 2);
	CHECK(r.mistakes == 0 && r.charCount == 6 && r.wordCount == 2);

	CHECK(run("", "the\n", &r) == 0);
}

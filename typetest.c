/*
 * typetest: A simple typing speed test. Not very precise. Prints a
 * given file line by line and has user reproduce each one. It records
 * WPM, CPM, number of mistakes, and total time.
 * usage: typetest file
 * author: Ben O'Neill <ben@oneill.sh>
 * license: MIT
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 * @brief struct to hold results of the typing test.
 * It contains the number of mistakes, character count, word count,
 * and total time taken in microseconds.
 */
typedef struct {
	unsigned int mistakes, charCount, wordCount;
	double totalTime;
} result_t;

static int replication_test(FILE *, FILE *, result_t *);
static void compare_line(const char *, size_t, const char *, size_t, result_t *);
static size_t text_length(const char *, size_t);
static double elapsed_time(const struct timespec *, const struct timespec *);
static double per_minute(unsigned int, double);

/* cppcheck-suppress constParameter ; keep the standard signature of main */
int main(int argc, char *argv[]) {
	FILE *fp;
	result_t r = {0};
	int lines;

	if (argc == 2) {
		fp = fopen(argv[1], "r");
		if (fp == NULL) {
			perror(argv[1]);
			exit(EXIT_FAILURE);
		}
	} else {
		fprintf(stderr, "usage: %s file\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	lines = replication_test(fp, stdin, &r);
	if (ferror(fp)) {
		perror(argv[1]);
		exit(EXIT_FAILURE);
	}
	fclose(fp);
	if (lines == 0) {
		fprintf(stderr, "%s: file is empty\n", argv[1]);
		exit(EXIT_FAILURE);
	}

	printf("Number of mistakes: %u\nCharacters per minute: "
			"%f\nWords per minute: %f\nTotal time (ms): %f\n",
			r.mistakes,
			per_minute(r.charCount, r.totalTime),
			per_minute(r.wordCount, r.totalTime),
			r.totalTime / 1000);
	return EXIT_SUCCESS;
}

/**
 * @brief replicate the given file line by line, with no time limit.
 * Stops early if the input ends.
 *
 * @param fp file to replicate contents of
 * @param in file to read typed lines from
 * @param r result_t to store results in
 * @return number of lines prompted for
 */
static int replication_test(FILE *fp, FILE *in, result_t *r) {
	struct timespec start = {0}, stop = {0};
	size_t lineSize = 0, typedSize = 0;
	char *line = NULL, *typed = NULL;
	ssize_t lineRead;
	int lines = 0, done = 0;

	while (!done && (lineRead = getline(&line, &lineSize, fp)) != -1) {
		size_t lineLen = text_length(line, lineRead);
		size_t typedLen = 0;

		line[lineLen] = '\0';
		printf("%s\n> ", line);
		fflush(stdout);
		if (lines++ == 0) {
			clock_gettime(CLOCK_MONOTONIC, &start);
		}

		ssize_t typedRead = getline(&typed, &typedSize, in);
		clock_gettime(CLOCK_MONOTONIC, &stop);
		if (typedRead != -1) {
			typedLen = text_length(typed, typedRead);
		}

		/* no newline means the input ended, so the rest isn't missing */
		if (typedRead == -1 || typed[typedRead - 1] != '\n') {
			done = 1;
			putchar('\n');
			if (lineLen > typedLen) {
				lineLen = typedLen;
			}
		}
		compare_line(line, lineLen, typed, typedLen, r);
	}

	r->totalTime = elapsed_time(&start, &stop);
	free(line);
	free(typed);
	return lines;
}

/**
 * @brief compare a typed line with the original by position, and add its
 * mistakes, characters and words to the results.
 *
 * @param line original line
 * @param lineLen length of line
 * @param typed line typed by the user
 * @param typedLen length of typed
 * @param r result_t to add to
 */
static void compare_line(const char *line, size_t lineLen, const char *typed, size_t typedLen, result_t *r) {
	int inWord = 0;

	for (size_t i = 0; i < typedLen; i++) {
		if (i >= lineLen || typed[i] != line[i]) {
			r->mistakes++;
		}

		if (isspace((unsigned char)typed[i])) {
			inWord = 0;
		} else {
			r->charCount++;
			if (!inWord) {
				r->wordCount++;
			}
			inWord = 1;
		}
	}

	if (lineLen > typedLen) {
		r->mistakes += lineLen - typedLen;
	}
}

/**
 * @brief get the length of a line without its line ending (LF or CRLF).
 *
 * @param line line to measure
 * @param len length of line, including the line ending
 * @return length without the line ending
 */
static size_t text_length(const char *line, size_t len) {
	if (len > 0 && line[len - 1] == '\n') {
		len--;
		if (len > 0 && line[len - 1] == '\r') {
			len--;
		}
	}
	return len;
}

/**
 * @brief get the time between two points in microseconds.
 *
 * @param start start time
 * @param stop stop time
 * @return microseconds from start to stop
 */
static double elapsed_time(const struct timespec *start, const struct timespec *stop) {
	return (stop->tv_sec - start->tv_sec) * 1000000.0
			+ (stop->tv_nsec - start->tv_nsec) / 1000.0;
}

/**
 * @brief get the rate per minute of a count.
 *
 * @param count number of characters or words
 * @param totalTime time taken in microseconds
 * @return count per minute, or 0 if no time has passed
 */
static double per_minute(unsigned int count, double totalTime) {
	if (totalTime <= 0) {
		return 0;
	}
	return count * (60.0 * 1000 * 1000) / totalTime;
}

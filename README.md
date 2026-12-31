# typetest: A typing speed tester

[![Coverage Status](https://coveralls.io/repos/github/bmoneill/typetest/badge.svg?branch=main)](https://coveralls.io/github/bmoneill/typetest?branch=main)

Prints a file line by line and has the user reproduce each one.
It prints WPM, CPM, number of mistakes, and total time.

## Building

```shell
make
```

Or, without make:

```shell
cc -o typetest typetest.c
```

### Installing

```shell
make install
```

This installs to `/usr/local/bin`. To install elsewhere, set `PREFIX` in
[config.mk](config.mk) or on the command line:

```shell
make PREFIX="$HOME/.local" install
```

`DESTDIR` is also supported. `make uninstall` removes the program; give it the
same `PREFIX` and `DESTDIR`.

## Usage

```shell
./typetest file
```

Type each line as shown and press Enter. Press Ctrl-D to end the test early;
only what you typed is scored. An empty file is an error.

### Scoring

Each line is compared with the original, position by position, when you press
Enter. Every wrong, missing, or extra character is one mistake. If you skip a
character, the ones after it are out of place and may count as mistakes too.

- CPM is the number of non-whitespace characters typed per minute.
- WPM is the number of whitespace-separated words typed per minute. These are
  actual words, not groups of five characters.
- Total time runs from the first prompt until the last line is entered. It is
  printed in milliseconds.

## Bugs

If you find a bug, submit an issue, PR, or email me with a description and/or patch.

## License

Copyright (c) 2025 Ben O'Neill <ben@oneill.sh>. This work is released under the
terms of the MIT License. See [LICENSE](LICENSE) for the license terms.

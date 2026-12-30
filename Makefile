include config.mk

BIN=typetest

SRC=typetest.c
OBJ=$(SRC:.c=.o)

all: $(BIN)

$(BIN): $(OBJ)
	$(LD) $(LDFLAGS) $^ -o $@

%.o: %.c
	$(CC) -c $(CFLAGS) $(CPPFLAGS) -o $@ $^

clean:
	rm -f $(OBJ) $(BIN)

dist:
	mkdir -p $(BIN)-$(VERSION)
	cp -rf $(BIN).c README.md LICENSE config.mk Makefile $(BIN)-$(VERSION)
	tar -cf $(BIN)-$(VERSION).tar $(BIN)-$(VERSION)
	gzip $(BIN)-$(VERSION).tar
	rm -rf $(BIN)-$(VERSION)

install: $(BIN)
	mkdir -p $(DESTDIR)/$(PREFIX)/bin
	cp -f $(BIN) $(DESTDIR)$(PREFIX)/bin/$(BIN)
	chmod 755 $(DESTDIR)$(PREFIX)/bin/$(BIN)

uninstall:
	rm -f $(DESTDIR)/$(PREFIX)/bin/$(BIN)

.PHONY: all clean dist install uninstall

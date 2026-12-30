include config.mk

BIN=typetest

SRC=typetest.c
OBJ=$(SRC:.c=.o)

DEST=$(if $(DESTDIR),$(DESTDIR)/)$(PREFIX)/bin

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
	gzip -f $(BIN)-$(VERSION).tar
	rm -rf $(BIN)-$(VERSION)

install: $(BIN)
	mkdir -p $(DEST)
	cp -f $(BIN) $(DEST)/$(BIN)
	chmod 755 $(DEST)/$(BIN)

uninstall:
	rm -f $(DEST)/$(BIN)

.PHONY: all clean dist install uninstall

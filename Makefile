PREFIX ?= /usr
CFLAGS ?= -O2 -Wall
GTK_CFLAGS := $(shell pkg-config --cflags gtk+-3.0 fontconfig)
GTK_LIBS := $(shell pkg-config --libs gtk+-3.0 fontconfig)

emoji-picker: main.c emojipicker.c emojipicker.h emojisymbols.h
	$(CC) $(CPPFLAGS) $(CFLAGS) $(GTK_CFLAGS) -o $@ main.c emojipicker.c $(LDFLAGS) $(GTK_LIBS)

install: emoji-picker
	install -Dm755 emoji-picker $(DESTDIR)$(PREFIX)/bin/emoji-picker
	install -Dm644 emoji-picker.desktop $(DESTDIR)$(PREFIX)/share/applications/emoji-picker.desktop

clean:
	rm -f emoji-picker

.PHONY: install clean

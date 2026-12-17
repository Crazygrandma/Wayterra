.PHONY: all setup build clean run install uninstall

PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin
DATADIR = $(PREFIX)/share/wayterra
WAYLAND_SESSIONS_DIR = $(PREFIX)/share/wayland-sessions

all: build

setup:
	meson setup build

build:
	meson setup build --reconfigure
	ninja -C build


# FIXME 
CURSOR_ENV ?= WLR_NO_HARDWARE_CURSORS=1

run: build
	$(CURSOR_ENV) ./build/wayterra

install: build
	install -Dm755 build/wayterra $(DESTDIR)$(BINDIR)/wayterra
	install -Dm644 wayterra.desktop $(DESTDIR)$(WAYLAND_SESSIONS_DIR)/wayterra.desktop
	install -d $(DESTDIR)$(DATADIR)/src
	cp -r src/shaders $(DESTDIR)$(DATADIR)/src/
	cp -r src/assets $(DESTDIR)$(DATADIR)/src/

uninstall:
	rm -f $(DESTDIR)$(BINDIR)/wayterra
	rm -f $(DESTDIR)$(WAYLAND_SESSIONS_DIR)/wayterra.desktop
	rm -rf $(DESTDIR)$(DATADIR)

clean:
	rm -rf build

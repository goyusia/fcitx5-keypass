FCITX_PREFIX ?= /var/lib/flatpak/app/org.fcitx.Fcitx5/x86_64/stable/active/files
CXX ?= g++
CPPFLAGS += -I$(FCITX_PREFIX)/include/Fcitx5/Core -I$(FCITX_PREFIX)/include/Fcitx5/Utils -I$(FCITX_PREFIX)/include/Fcitx5/Config
CXXFLAGS ?= -O2
CXXFLAGS += -std=c++20 -fPIC
LDLIBS += -L$(FCITX_PREFIX)/lib -lFcitx5Core -lFcitx5Utils
FCITX_DATA_HOME := $(HOME)/.var/app/org.fcitx.Fcitx5/data

.PHONY: all clean config install uninstall
all: build/libkeypass.so

build/libkeypass.so: src/keypass.cpp
	mkdir -p build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -shared $< $(LDFLAGS) $(LDLIBS) -o $@

config:
	mkdir -p build
	FCITX_LIBRARY="$(FCITX_DATA_HOME)/keypass/libkeypass" \
	  awk '/^Library=/{print "Library=" ENVIRON["FCITX_LIBRARY"]; next} {print}' keypass.conf.in \
	  > build/keypass.conf

install: build/libkeypass.so config
	install -d "$(DESTDIR)$(FCITX_DATA_HOME)/keypass" "$(DESTDIR)$(FCITX_DATA_HOME)/fcitx5/addon"
	install -m 755 build/libkeypass.so "$(DESTDIR)$(FCITX_DATA_HOME)/keypass/libkeypass.so.new"
	mv -f "$(DESTDIR)$(FCITX_DATA_HOME)/keypass/libkeypass.so.new" "$(DESTDIR)$(FCITX_DATA_HOME)/keypass/libkeypass.so"
	install -m 644 build/keypass.conf "$(DESTDIR)$(FCITX_DATA_HOME)/fcitx5/addon/keypass.conf"

uninstall:
	rm -f "$(DESTDIR)$(FCITX_DATA_HOME)/fcitx5/addon/keypass.conf" "$(DESTDIR)$(FCITX_DATA_HOME)/keypass/libkeypass.so"

clean:
	rm -f build/libkeypass.so build/keypass.conf

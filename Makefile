SHELL := /bin/sh
TOP := $(abspath .)
OUTER := $(abspath $(TOP)/..)
DIST := $(TOP)/build/dist
RELEASE := $(TOP)/game/release
PORTABLE_DATA := $(DIST)/portable
# cue-лист диска: если его нет, portable_cd.py делает его из image= (TNP.mds)
# через SR-SDK/tools/image/image.py.
CUE := $(OUTER)/TNP.cue
GAME_DATA := $(OUTER)/program_files
ANDROID_SDK := $(shell sed -n 's/^sdk.dir=//p' $(TOP)/android/local.properties)
ANDROID_NDK_HOME ?= $(lastword $(sort $(wildcard $(ANDROID_SDK)/ndk/*)))
ANDROID_JDK := $(ANDROID_SDK)/jdk
ANDROID_BUILD := $(TOP)/build/android
JNI_DIR := $(ANDROID_BUILD)/jniLibs/arm64-v8a
ASSETS_DIR := $(ANDROID_BUILD)/assets/game
SDL_SYSROOT := $(TOP)/build/sysroot-android-arm64/usr
NDK_SYSROOT := $(ANDROID_NDK_HOME)/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr
MINGW_BIN ?= /usr/x86_64-w64-mingw32/sys-root/mingw/bin

.PHONY: all host input recomp gen obj linux dist windows portable portable-data apk clean distclean help test build-sr regen-llasm

# Default target
all: linux windows

# Stage targets
host:
	scons stage=host

input:
	scons stage=input

recomp:
	scons stage=recomp

gen:
	scons stage=gen

obj:
	scons stage=obj

dist:
	scons stage=dist

# Native (Linux) build: the device follows the host -- pc64-linux on x86_64,
# arm64-linux on aarch64 (game.py: no -m64 there, the aarch64 gcc rejects it).
HOST_ARCH := $(shell uname -m)
ifeq ($(HOST_ARCH),aarch64)
LINUX_DEVICE := arm64-linux
else
LINUX_DEVICE := pc64-linux
endif
linux:
	scons stage=bin device=$(LINUX_DEVICE) -j$$(nproc)

# Windows cross build. Separate from `linux`: two concurrent scons
# invocations race on the shared build/ tree, so run them one at a time.
# Stages the MinGW runtime DLLs beside the exe (SDL2.dll is sdl2-compat and
# loads SDL3.dll) so build/bin/pc64-windows/ is self-contained.
windows:
	scons stage=bin device=pc64-windows -j$$(nproc)
	@for dll in SDL2.dll SDL3.dll SDL2_mixer.dll libwinpthread-1.dll; do \
		[ -f "$(MINGW_BIN)/$$dll" ] || { echo "Missing $$dll in $(MINGW_BIN)" >&2; exit 1; }; \
		cp -p "$(MINGW_BIN)/$$dll" "$(TOP)/build/bin/pc64-windows/$$dll"; \
	done

# Aliases
build-sr: host
regen-llasm: gen

# Portable game directory: the game files + its disc files + whatever audio the
# port plays.  Needs python3 + ffmpeg.  Built once; delete build/dist/portable
# to rebuild it.
#
portable-data:
	@if [ -f "$(PORTABLE_DATA)/tnp.exe" ]; then \
		echo "==> Portable data: $(PORTABLE_DATA)"; \
	else \
		command -v python3 >/dev/null || { echo "python3 not found"; exit 1; }; \
		command -v ffmpeg >/dev/null || { echo "ffmpeg not found"; exit 1; }; \
		test -f "$(CUE)" || { echo "CD image not found: $(CUE)"; exit 1; }; \
		test -f "$(GAME_DATA)/tnp.exe" || { echo "game data not found: $(GAME_DATA)"; exit 1; }; \
		echo "==> Portable data: making $(PORTABLE_DATA) from $(CUE) (ogg)"; \
		python3 $(TOP)/SR-SDK/tools/portable_cd.py "$(PORTABLE_DATA)" --cfg $(TOP)/game/portable.cfg --cue "$(CUE)" --audio ogg --quality 6; \
	fi

# Release archives in build/dist/: the port, its launchers/configs/readmes from
# game/release/, plus the game data; per platform.
#
portable: linux windows portable-data
	@echo "==> build/dist/take-no-prisoners-linux-x64"
	rm -rf $(DIST)/take-no-prisoners-linux-x64
	mkdir -p $(DIST)/take-no-prisoners-linux-x64
	cp $(TOP)/build/bin/$(LINUX_DEVICE)/take-no-prisoners $(DIST)/take-no-prisoners-linux-x64/
	cp $(RELEASE)/linux/TakeNoPrisoners.sh $(DIST)/take-no-prisoners-linux-x64/
	cp $(RELEASE)/linux/TakeNoPrisoners.cfg $(DIST)/take-no-prisoners-linux-x64/
	cp $(RELEASE)/linux/x64/readme-Linux.txt $(DIST)/take-no-prisoners-linux-x64/
	cp -a $(PORTABLE_DATA)/. $(DIST)/take-no-prisoners-linux-x64/
	chmod +x $(DIST)/take-no-prisoners-linux-x64/take-no-prisoners $(DIST)/take-no-prisoners-linux-x64/TakeNoPrisoners.sh
	tar -C $(DIST) -czf $(DIST)/take-no-prisoners-linux-x64.tar.gz take-no-prisoners-linux-x64
	@echo "==> build/dist/take-no-prisoners-windows-x64"
	rm -rf $(DIST)/take-no-prisoners-windows-x64
	mkdir -p $(DIST)/take-no-prisoners-windows-x64
	cp $(TOP)/build/bin/pc64-windows/take-no-prisoners.exe $(DIST)/take-no-prisoners-windows-x64/
	cp $(TOP)/build/bin/pc64-windows/*.dll $(DIST)/take-no-prisoners-windows-x64/
	cp $(RELEASE)/windows/TakeNoPrisoners.cmd $(DIST)/take-no-prisoners-windows-x64/
	cp $(RELEASE)/windows/TakeNoPrisoners.cfg $(DIST)/take-no-prisoners-windows-x64/
	cp $(RELEASE)/windows/x64/readme-Windows.txt $(DIST)/take-no-prisoners-windows-x64/
	cp -a $(PORTABLE_DATA)/. $(DIST)/take-no-prisoners-windows-x64/
	rm -f $(DIST)/take-no-prisoners-windows-x64.zip
	cd $(DIST) && zip -qr take-no-prisoners-windows-x64.zip take-no-prisoners-windows-x64
	@echo "OK: $(DIST)/take-no-prisoners-linux-x64.tar.gz"
	@echo "OK: $(DIST)/take-no-prisoners-windows-x64.zip"

# Android APK: native code via scons, then gradle; the result goes to build/dist/.
# All generated bits (.so, game data, gradle output/cache) land in build/android/.
apk: portable-data
	@test -n "$(ANDROID_NDK_HOME)" || { echo "NDK not found under $(ANDROID_SDK)/ndk"; exit 1; }
	@test -d "$(SDL_SYSROOT)" || { echo "SDL sysroot missing: $(SDL_SYSROOT)"; exit 1; }
	ANDROID_NDK_HOME="$(ANDROID_NDK_HOME)" scons stage=bin device=arm64-android -j$$(nproc)
	mkdir -p $(JNI_DIR) $(ANDROID_BUILD)/assets
	cp $(TOP)/build/bin/arm64-android/libmain.so $(JNI_DIR)/libmain.so
	cp $(SDL_SYSROOT)/lib/libSDL2.so $(SDL_SYSROOT)/lib/libSDL2_mixer.so $(JNI_DIR)/
	cp $(NDK_SYSROOT)/lib/aarch64-linux-android/libc++_shared.so $(JNI_DIR)/
	rm -rf $(ASSETS_DIR)
	cp -a $(PORTABLE_DATA) $(ASSETS_DIR)
	cd $(TOP)/android && JAVA_HOME="$(ANDROID_JDK)" PATH="$(ANDROID_JDK)/bin:$$PATH" ./gradlew --project-cache-dir $(ANDROID_BUILD)/gradle-cache assembleDebug --no-daemon
	mkdir -p $(DIST)
	cp $(ANDROID_BUILD)/gradle/outputs/apk/debug/app-debug.apk $(DIST)/take-no-prisoners-android-arm64.apk
	@echo "OK: $(DIST)/take-no-prisoners-android-arm64.apk"

# Clean
clean:
	@echo "==> Cleaning build/ run/ and artifacts"
	rm -rf $(TOP)/build $(TOP)/run
	rm -f $(TOP)/.sconsign.dblite $(TOP)/*.EXE $(TOP)/*.exe
	rm -rf $(TOP)/tools/shots $(TOP)/tools/shots-sdl $(TOP)/tools/shots-wine $(TOP)/tools/dosbox-overlay
	rm -f $(TOP)/tools/*.iso $(TOP)/tools/dosbox-tnp.conf

distclean: clean
	rm -rf $(TOP)/.sconsign.dblite* $(DIST)

# Quick test
test:
	@echo "==> Test: clean + build + verify"
	$(MAKE) clean >/dev/null
	$(MAKE) linux >/dev/null
	@test -f build/bin/$(LINUX_DEVICE)/take-no-prisoners && echo "OK: binary exists"

help:
	@echo "Targets:"
	@echo "  all (default)  build Linux + Windows binaries"
	@echo "  host           build host tools (SRW.exe + llasm)"
	@echo "  input          stage 0"
	@echo "  recomp         stage 2"
	@echo "  gen            stage 3"
	@echo "  obj            stage 4"
	@echo "  linux          build the native Linux binary (pc64-linux / arm64-linux)"
	@echo "  dist           stage 6 (if implemented)"
	@echo "  windows        build the Windows cross target (pc64-windows)"
	@echo "  portable       release archives in build/dist/ (port + game data)"
	@echo "  portable-data  make build/dist/portable (disc copy + ogg tracks) if missing"
	@echo "  apk            Android APK into build/dist/ (scons arm64-android + gradle)"
	@echo "  build-sr       alias for host"
	@echo "  regen-llasm    alias for gen"
	@echo "  clean          remove build/, run/, artifacts"
	@echo "  distclean      clean + caches + dist/"
	@echo "  test           quick integrity check"

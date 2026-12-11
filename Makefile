# Cataclysm: Dark Days Ahead 0.C — RetroFW 2.3 (RS-97 Plus)
#
#   source ~/retrofw-dev/env.sh
#   make            # cross-compile
#   make opk        # squashfs package

APP      := cataclysm
VERSION  := 0.C-retrofw
UPSTREAM := upstream

CROSS    ?= mipsel-linux-
STRIP    ?= $(CROSS)strip

.PHONY: all opk clean check-toolchain

all: check-toolchain build-bin

check-toolchain:
	@command -v $(CROSS)g++ >/dev/null 2>&1 || { \
	  echo "ERROR: $(CROSS)g++ not found — source ~/retrofw-dev/env.sh"; exit 1; }

.PHONY: build-bin
build-bin:
	$(MAKE) -C $(UPSTREAM) \
	  CROSS=$(CROSS) \
	  TILES=1 \
	  SOUND=0 \
	  LOCALIZE=0 \
	  RELEASE=1 \
	  USE_HOME_DIR=1 \
	  RETROFW=1 \
	  TARGETSYSTEM=LINUX \
	  RELEASE_FLAGS= \
	  WARNINGS="-Wall -Wno-unused-parameter -Wno-unused-variable -Wno-sign-compare -Wno-unused-but-set-variable -Wno-maybe-uninitialized -Wno-deprecated-declarations -Wno-class-memaccess -Wno-type-limits -Wno-unused-function -Wno-uninitialized" \
	  CXXFLAGS="-O2 -mips32 -fpermissive -fno-strict-aliasing -fno-var-tracking-assignments -pthread" \
	  LDFLAGS="-Wl,--as-needed -lpthread -lm"
	$(STRIP) $(UPSTREAM)/cataclysm-tiles

opk: all
	rm -rf build/opk-root
	mkdir -p build/opk-root/data build/opk-root/gfx build/opk-root/libs
	cp $(UPSTREAM)/cataclysm-tiles build/opk-root/$(APP)
	@if [ -n "$$SYSROOT" ]; then SR="$$SYSROOT"; \
	 elif [ -d "$$HOME/retrofw-dev/sdk-2.3/mipsel-RetroFW-linux-uclibc/sysroot" ]; then \
	   SR="$$HOME/retrofw-dev/sdk-2.3/mipsel-RetroFW-linux-uclibc/sysroot"; \
	 else echo "SYSROOT not set — source ~/retrofw-dev/env.sh"; exit 1; fi; \
	 for n in libSDL2-2.0.so libSDL2_image libSDL2_ttf libfreetype libpng16 libjpeg libtiff \
	          libwebp libbz2 libiconv libz.so; do \
	   for f in "$$SR"/usr/lib/$$n*; do \
	     [ -e "$$f" ] || continue; \
	     case "$$f" in *.la|*.a) continue ;; esac; \
	     cp -a "$$f" build/opk-root/libs/; \
	   done; \
	 done; \
	 ls -lh build/opk-root/libs | head
	cp -a $(UPSTREAM)/data/json build/opk-root/data/
	cp -a $(UPSTREAM)/data/font build/opk-root/data/
	rm -f build/opk-root/data/font/terminus.fon
	cp -a $(UPSTREAM)/data/raw build/opk-root/data/
	cp -a $(UPSTREAM)/data/names build/opk-root/data/
	cp -a $(UPSTREAM)/data/title build/opk-root/data/
	cp -a $(UPSTREAM)/data/motd build/opk-root/data/
	cp -a $(UPSTREAM)/data/credits build/opk-root/data/
	cp -a $(UPSTREAM)/data/recycling build/opk-root/data/
	cp -a $(UPSTREAM)/data/mods build/opk-root/data/
	cp -a $(UPSTREAM)/data/fontdata.json $(UPSTREAM)/data/changelog.txt \
	      $(UPSTREAM)/LICENSE.txt $(UPSTREAM)/README.txt \
	      build/opk-root/data/ 2>/dev/null || true
	# Lightweight pixel-art tilesets (RetroDays 10px, Hoder 16px, Tsu 16px) + fallback tiles.
	cp -a $(UPSTREAM)/gfx/tinytile.png $(UPSTREAM)/gfx/tile_config.json \
	      $(UPSTREAM)/gfx/tile.png \
	      $(UPSTREAM)/gfx/RetroDaysTileset10 \
	      $(UPSTREAM)/gfx/HoderTileset \
	      $(UPSTREAM)/gfx/TsuTileset \
	      build/opk-root/gfx/ 2>/dev/null || true
	cp opk/default.retrofw.desktop opk/cdda.sh opk/README.txt opk/icon.png \
	   build/opk-root/
	chmod +x build/opk-root/cdda.sh build/opk-root/$(APP)
	mksquashfs build/opk-root build/$(APP).opk -comp gzip -all-root -noappend -no-exports -no-xattrs
	cp build/$(APP).opk ./$(APP).opk
	@ls -lh ./$(APP).opk

clean:
	$(MAKE) -C $(UPSTREAM) clean || true
	rm -rf build $(APP).opk

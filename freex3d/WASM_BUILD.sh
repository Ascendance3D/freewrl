set -euo pipefail
export WASM_BUILD="true"
export BUILD_EMSDK="false"
# for wasm_x11_stubs.h
export FREEX3D_HOME=`pwd`
export FLOWER_DIR="$HOME/flower"
cd ~/emsdk
source emsdk_env.sh 

if [[  "$BUILD_EMSDK" == "true" ]]
then
	echo 'source "$HOME/emsdk/emsdk_env.sh"' >> $HOME/.bash_profile
	./emsdk install latest
	./emsdk activate latest
	sudo apt install zlib1g-dev libfreetype-dev libfreetype6
	embuilder build zlib freetype libpng libjpeg
fi
if [[  "$WASM_BUILD" == "true" ]]
then
	cd "$FREEX3D_HOME"
	#emconfigure ./configure   --host=wasm32-unknown-emscripten   --disable-shared   --enable-static   --with-target=x11   --with-javascript=duk   ac_cv_lib_z_deflate=yes   CFLAGS="-O2 -g2 -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1 -DANGLEPROJECT -DSTATUSBAR_HUD -DWASM_STUBS=1 -DFRONTEND_HANDLES_DISPLAY_THREAD"   CXXFLAGS="-O2 -g2 -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1 -DANGLEPROJECT -DSTATUSBAR_HUD -DWASM_STUBS=1 -DFRONTEND_HANDLES_DISPLAY_THREAD"   LDFLAGS="-O2 -g2 -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1 -sFULL_ES2=1 -sMAX_WEBGL_VERSION=2"   FREETYPE_CFLAGS="-sUSE_FREETYPE=1"   FREETYPE_LIBS="-sUSE_FREETYPE=1"   PNG_CFLAGS="-sUSE_LIBPNG=1"   PNG_LIBS="-sUSE_LIBPNG=1"   XML_CFLAGS="-I$HOME/wasm-sysroot/include/libxml2"   XML_LIBS="-L$HOME/wasm-sysroot/lib -lxml2 -sUSE_ZLIB=1"   XAW_CFLAGS=" "   XAW_LIBS=" "
	#emmake make clean
	#emmake make -C src/libtess -j1   CFLAGS="-O2 -g2 -I. -I../.. -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1 -DANGLEPROJECT -DSTATUSBAR_HUD -DWASM_STUBS=1 -DFRONTEND_HANDLES_DISPLAY_THREAD -UTARGET_X11 -Wno-error=incompatible-pointer-types -I${FREEX3D_HOME}/src/lib -include wasm_x11_stubs.h"   CXXFLAGS="-O2 -g2 -I. -I../.. -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1 -DANGLEPROJECT -DSTATUSBAR_HUD -DWASM_STUBS=1 -DFRONTEND_HANDLES_DISPLAY_THREAD -UTARGET_X11 -Wno-error=incompatible-pointer-types -I${FREEX3D_HOME}/src/lib -include wasm_x11_stubs.h" LDFLAGS="-O2 -g2 -sASSERTIONS=2 -sSAFE_HEAP=1 -sSTACK_OVERFLOW_CHECK=2 --profiling-funcs"

	#emmake make -C src/lib    -j1   CFLAGS="-O2 -g2 -I. -I../.. -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1 -DANGLEPROJECT -DSTATUSBAR_HUD -DWASM_STUBS=1 -DFRONTEND_HANDLES_DISPLAY_THREAD -UTARGET_X11 -Wno-error=incompatible-pointer-types -I${FREEX3D_HOME}/src/lib -include wasm_x11_stubs.h"   CXXFLAGS="-O2 -g2 -I. -I../.. -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1 -DANGLEPROJECT -DSTATUSBAR_HUD -DWASM_STUBS=1 -DFRONTEND_HANDLES_DISPLAY_THREAD -UTARGET_X11 -Wno-error=incompatible-pointer-types -I${FREEX3D_HOME}/src/lib -include wasm_x11_stubs.h" LDFLAGS="-O2 -g2 -sASSERTIONS=2 -sSAFE_HEAP=1 -sSTACK_OVERFLOW_CHECK=2 --profiling-funcs"

function linkapps() {
	emcc -O2 -g2 -sASSERTIONS=2 -sSAFE_HEAP=1 web_main.c wasm_link_stubs.c  src/lib/.libs/libFreeWRL.a   src/libtess/libtess.a   -Isrc/lib   -L$HOME/wasm-sysroot/lib -lxml2   -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1   -sFULL_ES2=1 -sMAX_WEBGL_VERSION=2   -sALLOW_MEMORY_GROWTH=1   -sASYNCIFY --profiling-funcs --emit-symbol-map -o test.html \
	--preload-file "test.x3d@/test.x3d" && google-chrome --user-data-dir=/tmp/fwdbg --enable-logging=stderr --v=0 http://127.0.0.1:8000/test.html &

	emcc -O2 -g2 -sASSERTIONS=2 -sSAFE_HEAP=1 web_main.c wasm_link_stubs.c  src/lib/.libs/libFreeWRL.a   src/libtess/libtess.a   -Isrc/lib   -L$HOME/wasm-sysroot/lib -lxml2   -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1   -sFULL_ES2=1 -sMAX_WEBGL_VERSION=2   -sALLOW_MEMORY_GROWTH=1   -sASYNCIFY --profiling-funcs --emit-symbol-map   -Wl,--error-limit=0 -o flowers.html \
	--preload-file "$FLOWER_DIR/freewrlflowers.x3d@/freewrlflowers.x3d" \
	--preload-file "$FLOWER_DIR/stpeters_back.png@/stpeters_back.png" \
	--preload-file "$FLOWER_DIR/stpeters_bottom.png@/stpeters_bottom.png" \
	--preload-file "$FLOWER_DIR/stpeters_front.png@/stpeters_front.png" \
	--preload-file "$FLOWER_DIR/stpeters_left.png@/stpeters_left.png" \
	--preload-file "$FLOWER_DIR/stpeters_right.png@/stpeters_right.png" \
	--preload-file "$FLOWER_DIR/stpeters_top.png@/stpeters_top.png" \
	--preload-file "$FLOWER_DIR/freewrl_flowers_chromatic.vs@/freewrl_flowers_chromatic.vs" \
	--preload-file "$FLOWER_DIR/freewrl.fs@/freewrl.fs" && google-chrome --user-data-dir=/tmp/fwdbg --enable-logging=stderr --v=0 http://127.0.0.1:8000/flowers.html &

	emcc -O2 -g2 -sASSERTIONS=2 -sSAFE_HEAP=1 web_main.c wasm_link_stubs.c  src/lib/.libs/libFreeWRL.a   src/libtess/libtess.a   -Isrc/lib   -L$HOME/wasm-sysroot/lib -lxml2   -sUSE_ZLIB=1 -sUSE_FREETYPE=1 -sUSE_LIBPNG=1 -sUSE_LIBJPEG=1   -sFULL_ES2=1 -sMAX_WEBGL_VERSION=2   -sALLOW_MEMORY_GROWTH=1   -sASYNCIFY --profiling-funcs --emit-symbol-map   -Wl,--error-limit=0 -o flowers2.html \
	--preload-file "$FLOWER_DIR/freewrlflowers2.x3d@/freewrlflowers2.x3d" \
	--preload-file "$FLOWER_DIR/stpeters_back.png@/stpeters_back.png" \
	--preload-file "$FLOWER_DIR/stpeters_bottom.png@/stpeters_bottom.png" \
	--preload-file "$FLOWER_DIR/stpeters_front.png@/stpeters_front.png" \
	--preload-file "$FLOWER_DIR/stpeters_left.png@/stpeters_left.png" \
	--preload-file "$FLOWER_DIR/stpeters_right.png@/stpeters_right.png" \
	--preload-file "$FLOWER_DIR/stpeters_top.png@/stpeters_top.png" \
	--preload-file "$FLOWER_DIR/freewrl_flowers_chromatic.vs@/freewrl_flowers_chromatic.vs" \
	--preload-file "$FLOWER_DIR/freewrl.fs@/freewrl.fs" && google-chrome --user-data-dir=/tmp/fwdbg --enable-logging=stderr --v=0 http://127.0.0.1:8000/flowers2.html &
}
	sleep 1
	linkapps
	python3 -m http.server 8000
fi

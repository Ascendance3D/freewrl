export LINUX_BUILD="true"
export FREEX3D_HOME=`pwd`

if [[  "$LINUX_BUILD" == "true" ]]
then
	cd "$FREEX3D_HOME"
	./autogen.sh
	# autoreconf -fiv
	# ./configure --help        # review the available options
	./configure --with-x --with-target=x11 --enable-libeai --enable-dis --enable-fonts

	make
	sudo make install
fi

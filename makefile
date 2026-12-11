CXX=g++
CXXW=i686-w64-mingw32-g++
CXXSRC=src/main.cpp src/player.cpp src/save.cpp
CXXOUTW=build-windows/life-cpp.exe
CXXOUTLF=life-cpp
CXXOUTL=build-linux/${CXXOUTLF}


PREFIX = /usr/local
BINDIR = $(PREFIX)/bin

install: linux
	@install -m 755 ${CXXOUTL} ${BINDIR}/${CXXOUTLF}

uninstall:
	@rm -f ${BINDIR}/${CXXOUTLF}

all: windows linux

windows:
	@mkdir -p build-windows
	@${CXXW} -std=c++26 ${CXXSRC} -lstdc++exp -o ${CXXOUTW}

linux:
	@mkdir -p build-linux
	@${CXX} -std=c++26 ${CXXSRC} -o ${CXXOUTL}

clean:
	@rm -rf build-windows
	@rm -rf build-linux
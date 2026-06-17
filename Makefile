UNAME=$(shell uname)
all:
ifeq ($(UNAME), Linux)
all:linux
endif
ifeq ($(UNAME), Windows)
all: windows
endif

linux:SimpleWindow.c
	gcc SimpleWindow.c -DTARGET_OS=$(UNAME) -lX11

windows:SimpleWindow.c
	gcc SimpleWindow.c -DTARGET_OS=$(UNAME)

clean:
	rm -f $(wildcard *.out)
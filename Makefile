# libdevmgr: talking to the device manager (svn r625), a library drivers link
C_CODE = dispatch.c hash.c new.c thread.c
CLEAN = libdevmgr.a

all: libdevmgr.a

LIB_NAME = libdevmgr

INSTALL_LIBS = libdevmgr.a
# devmgr/devmgr.h is in lib's include (svn r625)
INSTALL_HEADERS =

CFLAGS += -I$(STAGING)/include

include $(BUILD_HELPERS)/Makefile.common

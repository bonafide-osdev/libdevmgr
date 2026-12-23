# libdevmgr: what drivers and engines need, to deal with devmgr
C_CODE = init.c driver.c bus.c engine.c
CLEAN = libdevmgr.a

all: libdevmgr.a

LIB_NAME = libdevmgr
SHARED_LIB = libdevmgr
SHARED_DEPS = $(STAGING)/lib/libc.so

INSTALL_LIBS = libdevmgr.a

# (devmgr/devmgr.h is in lib)
CFLAGS += $(LIBC_CFLAGS)

include $(BUILD_HELPERS)/Makefile.common

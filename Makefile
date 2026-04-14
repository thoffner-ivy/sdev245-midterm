NAME = midterm
BUILD_DIR = bin
TARGET = $(BUILD_DIR)/$(NAME)
CFLAGS = /I"$(OPENSSL_INCLUDE_DIR)"
LDFLAGS = /LIBPATH:"$(OPENSSL_ROOT_DIR)"/lib/VC/x64/MD libssl.lib libcrypto.lib

default: $(TARGET)

ifdef MAKEDIR:
!IFDEF MAKEDIR

!INCLUDE toolchain\msvc.mk

RM = cmd /c del /q
RMDIR = cmd /c rmdir /s /q
SEP = \\
LINK = /link

!ELSE
else

ifneq ($(MAKECMDGOALS),clean)
include toolchain/$(TOOLCHAIN).mk
endif

ifeq ($(OS),Windows_NT)
RM = cmd /c del /q
RMDIR = cmd /c rmdir /s /q
SEP = \\
LINK = /link
else
RM = rm -f
RMDIR = rm -rf
SEP = /
endif

endif
!ENDIF :

$(TARGET): src/main.$(OBJ_EXT)
	$(CC) src/main.$(OBJ_EXT) $(EFLAG) $@ $(LINK) $(LDFLAGS)

src/main.$(OBJ_EXT): src/main.c $(BUILD_DIR)
	$(CC) -c src/main.c $(OFLAG) $@ $(CFLAGS)

clean:
	$(RMDIR) $(BUILD_DIR)
	$(RM) src$(SEP)main.o src$(SEP)main.obj

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

ifndef OO_PS4_TOOLCHAIN
	$(error OO_PS4_TOOLCHAIN nao esta definido)
endif
ifndef GOLDHEN_SDK
	$(error GOLDHEN_SDK nao esta definido)
endif

TARGET   := ViegasMenu.prx
PROJDIR  := $(CURDIR)
SRCDIR   := $(PROJDIR)/src
INCDIR   := $(PROJDIR)/include
OBJDIR   := $(PROJDIR)/build

CC       := clang
CXX      := clang++
LD       := ld.lld
CREATE_FSELF := $(OO_PS4_TOOLCHAIN)/bin/linux/create-fself

CFLAGS   := --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -O2 -Wall -I$(OO_PS4_TOOLCHAIN)/include -I$(OO_PS4_TOOLCHAIN)/include/c++/v1 -I$(GOLDHEN_SDK)/include -I$(INCDIR)

CXXFLAGS := $(CFLAGS) -std=c++17 -fno-exceptions -fno-rtti

LDFLAGS  := -m elf_x86_64 -pie --script $(OO_PS4_TOOLCHAIN)/link.x --eh-frame-hdr -L$(OO_PS4_TOOLCHAIN)/lib -L$(GOLDHEN_SDK) -lGoldHEN_Hook -lc -lc++ -lkernel -lSceLibcInternal

SRC      := $(wildcard $(SRCDIR)/*.cpp)
OBJ      := $(patsubst $(SRCDIR)/%.cpp, $(OBJDIR)/%.o, $(SRC))

all: $(TARGET)

$(TARGET): $(OBJ)
	$(LD) $(OBJ) -o $(OBJDIR)/ViegasMenu.elf $(LDFLAGS)
	$(CREATE_FSELF) -in=$(OBJDIR)/ViegasMenu.elf --out=$(TARGET) --lib=$(TARGET)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) $(TARGET)

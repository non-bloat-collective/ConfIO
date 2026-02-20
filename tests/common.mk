export CFLAGS CPPFLAGS LDFLAGS LDLIBS DEBUG ASAN O

SRCDIR ?= .
OBJDIR ?= obj
OUTDIR ?= .

CONFIO_DIR ?= ../../
CONFIO_SRCDIR ?= $(CONFIO_DIR)/src
CONFIO_INCDIR ?= $(CONFIO_DIR)/include
CONFIO_OUTDIR ?= $(CONFIO_DIR)/lib

CONFIO_SOURCES := $(wildcard $(CONFIO_SRCDIR)/*.c)

ifneq ($(DEBUG),y)
    OBJDIR := $(OBJDIR)/release
else
    OBJDIR := $(OBJDIR)/debug
endif
ifeq ($(ASAN),y)
    OBJDIR := $(OBJDIR)_asan
endif

SOURCES := $(wildcard $(SRCDIR)/*.c)
OBJECTS := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))

BIN := $(notdir $(CURDIR))
TARGET := $(OUTDIR)/$(BIN)

CC ?= gcc
LD := $(CC)
_CC := $(TOOLCHAIN)$(CC)
_LD := $(TOOLCHAIN)$(LD)

_CFLAGS := $(CFLAGS) -std=c99 -Wall -Wextra -Wuninitialized -Wundef
_CPPFLAGS := $(CPPFLAGS) -I$(CONFIO_INCDIR) -I$(CONFIO_SRCDIR) -DTESTNAME='"$(BIN)"'
_LDFLAGS := $(LDFLAGS) -L$(CONFIO_OUTDIR)
_LDLIBS := $(LDLIBS) -lconfio

ifeq ($(DEBUG),y)
    _CFLAGS += -g -fsanitize=address -fno-omit-frame-pointer -Wdouble-promotion
    #_CFLAGS += -Wconversion
    _LDFLAGS += -fsanitize=address
    O ?= g
else
    _CPPFLAGS += -DNDEBUG
    O ?= 2
endif
_CFLAGS += -O$(O)
ifeq ($(ASAN),y)
    _CFLAGS += -fsanitize=address
    _LDFLAGS += -fsanitize=address
endif

.SECONDEXPANSION:

define mkdir
if [ ! -d '$(1)' ]; then echo 'Creating $(1)/...'; mkdir -p '$(1)'; fi; true
endef
define rm
if [ -f '$(1)' ]; then echo 'Removing $(1)...'; rm -f '$(1)'; fi; true
endef
define rmdir
if [ -d '$(1)' ]; then echo 'Removing $(1)/...'; rm -rf '$(1)'; fi; true
endef

deps.filter := %.c %.h
deps.option := -MM
define deps
$$(filter $$(deps.filter),,$$(shell $(_CC) $(_CFLAGS) $(_CPPFLAGS) -E $(deps.option) $(1)))
endef

run: build
	@echo Running $(BIN)...
	@'$(dir $(BIN))$(notdir $(BIN))' $(RUNFLAGS)

build: $(TARGET)
	@:

$(OUTDIR):
	@$(call mkdir,$@)

$(OBJDIR):
	@$(call mkdir,$@)

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(call deps,$(SRCDIR)/%.c) | $(OBJDIR) $(OUTDIR)
	@echo Compiling $(notdir $(CURDIR))/$<...
	@$(_CC) $(_CFLAGS) $(_CPPFLAGS) $< -c -o $@
	@echo Compiled $(notdir $(CURDIR))/$<

$(TARGET): $(OBJECTS) $(CONFIO_OUTDIR)/libconfio.a | $(OUTDIR)
	@echo Linking $@...
	@$(_LD) $(_LDFLAGS) $(OBJECTS) $(_LDLIBS) -o $@
	@echo Linked $@

$(CONFIO_OUTDIR)/libconfio.a: $(CONFIO_SOURCES)
	@$(MAKE) -C $(CONFIO_DIR) static

clean:
	@$(call rmdir,$(OBJDIR))

distclean: clean
	@$(call rm,$(TARGET))

.PHONY: build run clean distclean

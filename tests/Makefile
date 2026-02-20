export

DIRS := $(patsubst %/,%,$(dir $(wildcard */)))

RUN := $(DIRS:%=run\ %)
BUILD := $(DIRS:%=build\ %)
CLEAN := $(DIRS:%=clean\ %)
DISTCLEAN := $(DIRS:%=distclean\ %)

all run: $(RUN)
$(RUN):
	@$(MAKE) -C $(wordlist 2,2,$@) -f ../common.mk run

build: $(BUILD)
$(BUILD):
	@$(MAKE) -C $(wordlist 2,2,$@) -f ../common.mk build

clean: $(CLEAN)
$(CLEAN):
	@$(MAKE) -C $(wordlist 2,2,$@) -f ../common.mk clean

distclean: $(DISTCLEAN)
$(DISTCLEAN):
	@$(MAKE) -C $(wordlist 2,2,$@) -f ../common.mk distclean

ls:
	@printf '%s\n' $(DIRS)

.PHONY: all run $(RUN) build $(BUILD) clean $(CLEAN) distclean $(DISTCLEAN) ls

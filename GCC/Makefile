# Builds NeoDesk with GCC for the Atari (m68k-atari-mintelf). See README.md.
# The sources are the ones Pure C uses; prep.py makes copies GCC can read.

CROSS   ?= m68k-atari-mintelf-
CC      := $(CROSS)gcc
AS      := $(CROSS)as
LD      := $(CROSS)ld
AR      := $(CROSS)ar
PYTHON  ?= python3

BUILD   ?= build
S       := $(BUILD)/src
N       := $(S)/neodesk
G       := $(N)/gui/gui
L       := $(BUILD)/lib

ABI     := -m68000 -mshort -mfastcall
OPT     ?= -Os
# Pure C lets the same memory be used as different types, has signed chars
# and unsigned bit-fields, and does no tricks with library function names.
# -fno-merge-constants: NEODESK1.C reads the .MSG files into the space that
#   the strings in NEO1MSGS.C, MSGS.C and ICONMSGS.C take up, in order.
# -fno-aggressive-loop-optimizations: some loops run through all rows of an
#   array with pixel[0][i].
# -ffunction-sections: some functions that nothing uses call functions that
#   do not exist, so the linker has to drop them, as Pure C's does.
# Sibling calls: this GCC cannot make them to cdecl functions (gcc 13.5).
CFLAGS  := $(ABI) $(OPT) -std=gnu89 -fomit-frame-pointer \
	-fno-strict-aliasing -fno-builtin -funsigned-bitfields -fsigned-char \
	-fwrapv -fno-delete-null-pointer-checks -fno-merge-constants \
	-fno-aggressive-loop-optimizations -fno-toplevel-reorder \
	-fno-inline-functions-called-once \
	-fno-optimize-sibling-calls -ffreestanding -ffunction-sections \
	-nostdinc -Iinclude -include gnuc.h
WARN    ?= -Wall -Wno-parentheses -Wno-dangling-else -Wno-char-subscripts \
	-Wno-unknown-pragmas -Wno-pointer-sign -Wno-comment -Wno-missing-braces \
	-Wno-strict-prototypes -Wno-implicit-int -Wno-switch -Wno-main \
	-Wno-unused -Wno-endif-labels -Wno-misleading-indentation \
	-Wno-maybe-uninitialized -Wno-incompatible-pointer-types \
	-Wno-return-type -Wno-array-bounds \
	-Werror=implicit-function-declaration -Werror=sequence-point
INC     := -I$(N) -I$(N)/gui -I$(N)/settings -I$(N)/iconedit \
	-I$(BUILD)/include
$(N)/help/%.o: INC += -I$(G)

# the objects of each program; the first one is where it starts
CRT     := $(BUILD)/crt0.o
ME      := $(L)/multevnt.o
OBJ_NEODESK1.PRG := $(CRT) $(addprefix $(N)/,neodesk1.o neomasts.o \
	neo1msgs.o nalloc.o decomp.o cattgios.o)
OBJ_NEODES22.EXE := $(addprefix $(N)/,nd_asm.o usemenux.o dialogs.o \
	d_03_0xx.o macro.o xacc.o d_04_00x.o clip_302.o copy.o msgs.o \
	pointers.o inf_load/inf_offs.o showpic/showpic.o floyd.o \
	showpic/tiny.o gui/guiinitx.o cattgios.o) $(ME)
OBJ_ND_VDI.EXE   := $(BUILD)/start_nd_vdi.o $(N)/nd_vdi/nd_vdi.o
OBJ_GUI.EXE      := $(BUILD)/start_gui.o $(addprefix $(G)/,guiloadx.o \
	graphics.o graf.o form_do.o rsrc.o objc.o asm.o menu.o windows.o) $(ME)
OBJ_HELP.EXE     := $(BUILD)/start_help.o $(addprefix $(N)/help/,helpx.o \
	graphics.o)
OBJ_ICONEDIT.EXE := $(addprefix $(N)/iconedit/,iconedts.o iconedix.o \
	iconmsgs.o)
OBJ_SETTINGS.EXE := $(BUILD)/start_settings.o $(N)/settings/settingx.o
OBJ_NEOLOAD.PRG  := $(CRT) $(N)/newtrap.o $(N)/neoload/neoload.o
OBJ_NEOCNTRL.ACC := $(CRT) $(S)/neocntrl/clkjmp.o $(S)/neocntrl/neocntrl.o \
	$(ME)
OBJ_NEOQUEUE.ACC := $(CRT) $(S)/q/neoq.o $(S)/q/neoqueue.o $(ME)
OBJ_TRASHCAN.ACC := $(CRT) $(S)/trashcan/trash.o $(S)/trashcan/trashcan.o \
	$(ME)
OBJ_NEO_CLI.ACC  := $(S)/cli/neo_clis.o $(S)/cli/neo_cli.o $(L)/calwsave.o \
	$(ME)
OBJ_CFG_CLI.PRG  := $(CRT) $(S)/cli/cfg_cli.o
OBJ_INF_LOAD.PRG := $(CRT) $(N)/inf_load/inf_load.o $(ME)

# stack sizes: none for the programs that NEODESK1 loads, they use its stack
STACK_NEODESK1.PRG := 5000
STACK_NEOLOAD.PRG  := 1024
STACK_NEOCNTRL.ACC := 1500
STACK_NEOQUEUE.ACC := 1500
STACK_TRASHCAN.ACC := 1500
STACK_NEO_CLI.ACC  := 2500
STACK_CFG_CLI.PRG  := 1000
STACK_INF_LOAD.PRG := 4096

# the first function of the ones that are all C
START_nd_vdi   := initialize
START_gui      := gui_load
START_help     := help_load
START_settings := set_start

# a symbol in the first object of the ones that start with assembler code
ENTRY_NEODES22.EXE := StkLim
ENTRY_ICONEDIT.EXE := StkLim
ENTRY_NEO_CLI.ACC  := config

PARTS   := ND_VDI.EXE NEODES22.EXE GUI.EXE HELP.EXE ICONEDIT.EXE SETTINGS.EXE
PROGS   := NEOLOAD.PRG NEOCNTRL.ACC NEOQUEUE.ACC TRASHCAN.ACC NEO_CLI.ACC \
	CFG_CLI.PRG INF_LOAD.PRG
LIB     := $(BUILD)/libnd.a
LIBOBJ  := $(addprefix $(BUILD)/lib_,aes.o vdi.o tos.o string.o tosasm.o) \
	$(L)/pc10bind.o
LIBGCC  := $(shell $(CC) $(ABI) -print-libgcc-file-name)

all: $(BUILD)/NEODESK.EXE $(PROGS:%=$(BUILD)/%)

$(BUILD)/NEODESK.EXE: $(BUILD)/NEODESK1.PRG $(PARTS:%=$(BUILD)/%) ndpack.py
	@$(PYTHON) ndpack.py $< $@ ND_VDI.EXE=$(BUILD)/ND_VDI.EXE \
		NEODESK2.EXE=$(BUILD)/NEODES22.EXE GUI.EXE=$(BUILD)/GUI.EXE \
		HELP.EXE=$(BUILD)/HELP.EXE \
		ICONEDIT.EXE=$(BUILD)/ICONEDIT.EXE \
		DATA.EXE=$(BUILD)/SETTINGS.EXE

# muldefs: some programs have their own Malloc(), memcpy() or Blitmode().
# The first one counts, and the library comes last.
.SECONDEXPANSION:
$(BUILD)/%.EXE $(BUILD)/%.PRG $(BUILD)/%.ACC: $$(OBJ_$$(@F)) $(LIB) prg.ld \
		mkprg.py
	@$(LD) -m m68kelf -q -T prg.ld --no-warn-rwx-segments \
		-z muldefs \
		--gc-sections -e $(or $(ENTRY_$(@F)),_start) --defsym _StkSize=$(or $(STACK_$(@F)),0) \
		-Map $@.map -o $@.elf $(OBJ_$(@F)) $(LIB) $(LIBGCC)
	@$(PYTHON) mkprg.py $@.elf $@

# copies of the sources
SOURCES := $(shell find ../SRC ../LIB ../INCLUDE -name '*.[CHS]' -o \
	-name '*.R[HS]*')
$(BUILD)/.prep: $(SOURCES) prep.py
	$(PYTHON) prep.py $(BUILD)
	@touch $@

ASMOBJ  := $(addprefix $(N)/,nd_asm.o neomasts.o decomp.o cattgios.o \
	pointers.o newtrap.o showpic/tiny.o iconedit/iconedts.o \
	gui/gui/asm.o) $(addprefix $(S)/,neocntrl/clkjmp.o q/neoq.o \
	trashcan/trash.o cli/neo_clis.o) $(L)/calwsave.o $(L)/pc10bind.o
COBJ    := $(filter-out $(ASMOBJ),$(filter $(S)/% $(L)/%,$(sort \
	$(foreach p,NEODESK1.PRG $(PARTS) $(PROGS),$(OBJ_$(p))))))

$(COBJ): %.o: $(BUILD)/.prep Makefile $(wildcard include/*.h)
	@echo CC $@
	@$(CC) $(CFLAGS) $(WARN) $(INC) -fstack-usage -c -o $@ $*.c
$(ASMOBJ): %.o: $(BUILD)/.prep pasm2gas.py
	@echo AS $@
	@$(PYTHON) pasm2gas.py -DDEBUG=0 -DDEMO=0 $*.s $(@:.o=.gas)
	@$(AS) -m68000 -o $@ $(@:.o=.gas)

$(BUILD)/start_%.o: Makefile | $(BUILD)/.prep
	echo '.globl _start; _start: jmp ($(START_$*)).l' | $(AS) -m68000 -o $@ -

$(LIB): $(LIBOBJ)
	rm -f $@
	@$(AR) rcs $@ $^
$(BUILD)/lib_%.o: lib/%.c Makefile $(wildcard include/*.h) $(BUILD)/.prep
	@echo CC $@
	@$(CC) $(CFLAGS) $(WARN) $(INC) -c -o $@ $<
$(BUILD)/lib_%.o: lib/%.S | $(BUILD)/.prep
	$(CC) $(ABI) -c -o $@ $<
$(BUILD)/crt0.o: lib/crt0.S | $(BUILD)/.prep
	$(CC) $(ABI) -c -o $@ $<

clean:
	rm -rf $(BUILD)

.PHONY: all clean

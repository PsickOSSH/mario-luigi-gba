# ============================================================================
# GBA Makefile
# ============================================================================

TARGETS := mario-luigi
ARCH := -mcpu=arm7tdmi -mtune=arm7tdmi -mthumb -mthumb-interwork

ASFLAGS := -g $(ARCH)
CFLAGS  := -Wall -Wextra -O2 -mcpu=arm7tdmi -mtune=arm7tdmi -fomit-frame-pointer -ffast-math -I./include
CXXFLAGS := $(CFLAGS) -fno-rtti -fno-exceptions

LDFLAGS := -g $(ARCH) -specs=gba.specs -Wl,--gc-sections -Wl,--warn-common

LIBS := -lm -L$(DEVKITPRO)/libgba/lib -lgba

export PATH := $(DEVKITARM)/bin:$(PATH)

# ============================================================================
# Recherche récursive des fichiers
# ============================================================================
CFILES := $(notdir $(shell find source gfx -name '*.c'))
SFILES := $(notdir $(shell find gfx -name '*.s'))

# Trouver tous les sous-dossiers pour VPATH et INCLUDE
SUBDIRS := $(shell find source gfx -type d)
VPATH := $(SUBDIRS)
INCLUDE := -Iinclude -I$(DEVKITPRO)/libgba/include $(addprefix -I,$(SUBDIRS))

OFILES := $(CFILES:.c=.c.o) $(SFILES:.s=.s.o)
DEPENDS := $(OFILES:.o=.d)

TARGET := $(TARGETS).gba
ELF := $(TARGETS).elf

# ============================================================================

%.c.o : %.c
	@echo Compiling $(notdir $<)
	@arm-none-eabi-gcc -MMD $(CFLAGS) $(INCLUDE) -c $< -o $@

%.s.o : %.s
	@echo Assembling $(notdir $<)
	@arm-none-eabi-gcc -MMD $(ASFLAGS) -c $< -o $@

$(ELF) : $(OFILES)
	@echo Linking $(notdir $@)
	@arm-none-eabi-gcc $(LDFLAGS) $^ $(LIBS) -o $@

$(TARGET) : $(ELF)
	@echo Creating $(notdir $@)
	@arm-none-eabi-objcopy -O binary $< $@
	@gbafix $@

.PHONY: clean
clean:
	@echo Cleaning...
	@rm -f $(OFILES) $(DEPENDS) $(ELF) $(TARGET)

-include $(DEPENDS)

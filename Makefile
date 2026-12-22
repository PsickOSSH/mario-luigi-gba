TARGET  := mario-luigi
BUILD   := build
ARCH    := -mcpu=arm7tdmi -mtune=arm7tdmi -mthumb -mthumb-interwork

CC      := arm-none-eabi-gcc
OBJCOPY := arm-none-eabi-objcopy
export PATH := $(DEVKITARM)/bin:$(DEVKITPRO)/tools/bin:$(PATH)

DIRS    := $(shell find source gfx -type d)
INCLUDE := -Iinclude -I$(DEVKITPRO)/libgba/include $(addprefix -I,$(DIRS))
CFLAGS  := -g -Wall -Wextra -O2 -mcpu=arm7tdmi -mtune=arm7tdmi -fomit-frame-pointer -ffast-math
LDFLAGS := -g $(ARCH) -specs=gba.specs -Wl,--gc-sections
LIBS    := -L$(DEVKITPRO)/libgba/lib -lgba

CFILES  := $(notdir $(shell find source gfx -name '*.c'))
OBJECTS := $(addprefix $(BUILD)/,$(CFILES:.c=.o))
VPATH   := $(DIRS)

.PHONY: all clean
all: $(TARGET).gba

$(BUILD):
	@mkdir -p $@

$(BUILD)/%.o: %.c | $(BUILD)
	@echo Compiling $<
	@$(CC) -MMD -MP $(CFLAGS) $(INCLUDE) -c $< -o $@

$(TARGET).elf: $(OBJECTS)
	@echo Linking $@
	@$(CC) $(LDFLAGS) $^ $(LIBS) -o $@

$(TARGET).gba: $(TARGET).elf
	@echo Creating $@
	@$(OBJCOPY) -O binary $< $@
	@gbafix $@

clean:
	@rm -rf $(BUILD) $(TARGET).elf $(TARGET).gba

-include $(OBJECTS:.o=.d)

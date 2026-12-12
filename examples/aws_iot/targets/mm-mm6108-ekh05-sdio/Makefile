#
# Copyright 2023-2026 Morse Micro
#
# SPDX-License-Identifier: Apache-2.0
#

#
# This file is only used for building with make.
#

APP_NAME = aws_iot

PLATFORM = mm-mm6108-ekh05-sdio


# Path to root of the MM IoT SDK package. This will need to be overriden  with the path to
# the unzipped MM IoT SDK if it is moved from its current location.
MMIOT_ROOT ?= ../../../../framework

-include $(MMIOT_ROOT)/mk/misc.mk

# Build type. Valid values:
#  - debug:         optimized for debugging at the cost of code size and CPU usage; also enables
#                   various extra checks that are not included in `production` builds
#  - production:    optimized for production
BUILDTYPE ?= production

# Name of directory in which to put build outputs and intermediate files
ifeq ($(BUILDTYPE),production)
BUILD_DIR ?= build
else
BUILD_DIR ?= build_$(BUILDTYPE)
endif

# Names of executable files to generate
ELF_FILE = $(BUILD_DIR)/$(APP_NAME).elf
BIN_FILE = $(BUILD_DIR)/$(APP_NAME).bin
MBIN_FILE = $(BUILD_DIR)/$(APP_NAME).mbin

# Set VERBOSE env var to get more verbose output
ifeq ($(VERBOSE),)
QUIET = @
endif

# Set BUILD_MORSELIB_FROM_SOURCE to a non-empty string to build Morselib from source.
# Note that BUILD_MORSELIB_FROM_SOURCE is enabled by default, but can be set to an empty string to
# instead link against the precompiled morselib libraries.
# The precompiled morselib libraries are deprecated and will be removed in a future release.
BUILD_MORSELIB_FROM_SOURCE?=y

# Set BUILD_SUPPLICANT_FROM_SOURCE to a non-empty string to build the WPA Supplicant from source
# and link against libmorse_nosupplicant.a. If this is set, the crypto will also be built from
# source using mbedTLS.
# Note that this will take precedence over BUILD_SUPPLICANT_CRYPTO_FROM_SOURCE if both are set.
#BUILD_SUPPLICANT_FROM_SOURCE=y

# Set BUILD_SUPPLICANT_CRYPTO_FROM_SOURCE to a non-empty string to build the WPA Supplicant crypto
# from source using mbedTLS.
# Note that BUILD_SUPPLICANT_CRYPTO_FROM_SOURCE is enabled by default, but can be set to an empty
# string to disable it.
BUILD_SUPPLICANT_CRYPTO_FROM_SOURCE?=y


# Set BUILD_WITH_MBEDTLS_ECC_HW_CRYPTO to a non-empty string to enable hardware acceleration of
# mbedTLS ECC operations where supported by the platform. BUILD_WITH_MBEDTLS_ECC_HW_CRYPTO will be
# ignored for platforms that do not have hardware crypto support.
# Note that BUILD_WITH_MBEDTLS_ECC_HW_CRYPTO is enabled by default, but can be set to an empty
# string to disable it.
BUILD_WITH_MBEDTLS_ECC_HW_CRYPTO?=y
# Set ENABLE_AP_MODE to a non-empty string to enable additional build time configuration to support
# AP mode. This will increase heap allocations and compile the WPA supplicant with AP mode support.
# Additional memory increase is indicative only.
#ENABLE_AP_MODE=y


# Whether or not Fleet Provisioning functionality is enabled.
# Options:
# - 0
# - 1
ENABLE_PROVISIONING_APP ?= 1

# Whether or not AWS Shadow functionality is enabled.
# Options:
# - 0
# - 1
ENABLE_SHADOW_APP ?= 1

# This determines the network stack that will be built.
# Options:
# - lwip
IP_STACK ?= lwip

# This enables/disables IPv4 support.
# Options:
# - 0
# - 1
MMIPAL_IPV4_ENABLED ?= 1

# This enables/disables IPv6 support.
# Options:
# - 0
# - 1
MMIPAL_IPV6_ENABLED ?= 0


# Add build defines to enable NIST elliptic curves P-384 and P-521. Enable if using SAE/OWE groups
# 20 and 21, or if you require them for your cryptographic operations. Enabling these curves
# increases FLASH usage by ~6KB and ~5KB respectively for platforms with SW crypto, and <1KB for
# platforms with HW crypto.
ifneq ($(ENABLE_MBEDTLS_P384),)
BUILD_DEFINES += MBEDTLS_ECP_DP_SECP384R1_ENABLED
endif
ifneq ($(ENABLE_MBEDTLS_P521),)
BUILD_DEFINES += MBEDTLS_ECP_DP_SECP521R1_ENABLED
endif
# Example source files
APP_DIR = ../..
SRCS_C = $(wildcard $(APP_DIR)/src/*.c)
SRCS_CPP = $(wildcard $(APP_DIR)/src/*.cpp)
SRCS_H = $(wildcard $(APP_DIR)/src/*.h)

INCLUDES += $(APP_DIR)/src


BUILD_DEFINES += APP_HEAP=21480
BUILD_DEFINES += AWS_LOG_LEVEL=1
BUILD_DEFINES += SNTP_DO_NOT_USE_CUSTOM_CONFIG
BUILD_DEFINES += ENABLE_PROVISIONING_APP=$(ENABLE_PROVISIONING_APP)
BUILD_DEFINES += ENABLE_SHADOW_APP=$(ENABLE_SHADOW_APP)



# Strict C flags (may be overridden for third-party code as required)
CFLAGS += -Werror -Wall -Wextra
CONLYFLAGS += -Wc++-compat

# Explicitly specify the C standard version that has been assumed. Your mileage may vary if other
# versions are used.
CONLYFLAGS += -std=gnu11

ifeq ($(EXCLUDE_MMCONFIG),1)
BUILD_DEFINES += EXCLUDE_MMCONFIG=$(EXCLUDE_MMCONFIG)
endif

ifneq ($(ENABLE_AP_MODE),)
BUILD_SUPPLICANT_WITH_AP=y
# Maximum number of STAs connected to the AP. Used to programmatically configure the additional
# memory requirements. Can be overridden as appropriate.
MAX_STAS ?= 4

ifneq ($(shell echo $(MAX_STAS) | grep "[^0-9]"),)
$(error MAX_STAS='$(MAX_STAS)' is not an integer)
endif

BUILD_DEFINES += MAX_STAS=$(MAX_STAS)

# Additional heap of 5k * max connected STAs. This excludes additional memory for mmpkts
BUILD_DEFINES += AP_MODE_HEAP=$(shell echo $$(($(MAX_STAS) * 5000)))

# Additional memory for tracking allocations in debug mode
DEBUG_BUILD_DEFINES += MAX_ALLOCATIONS=$(shell echo $$((250 + ($(MAX_STAS) * 40))))

# Increase packet memory to accomodate additional stations traffic. This is indicative only.
MMPKTMEM_TX_POOL_N_BLOCKS = $(shell echo $$((32 + ($(MAX_STAS) * 2))))
MMPKTMEM_RX_POOL_N_BLOCKS = $(shell echo $$((32 + ($(MAX_STAS) * 2))))

# Enable reserved management frame pool for reliable beacon allocation and management frames to
# associating STAs
BUILD_DEFINES += MMPKTMEM_TX_MGMT_POOL_N_BLOCKS=4
endif

ifneq ($(BUILD_SUPPLICANT_WITH_AP)$(BUILD_SUPPLICANT_WITH_DPP)$(BUILD_MORSELIB_FROM_SOURCE),)
BUILD_SUPPLICANT_FROM_SOURCE=y
endif

# Ensure all is the first rule
all:

# Import Makefile fragments for the various components
include $(MMIOT_ROOT)/mk/utils.mk
include $(MMIOT_ROOT)/mk/app_utils.mk

include $(MMIOT_ROOT)/mk/platform-$(PLATFORM).mk    # Note this provides CORE

include $(MMIOT_ROOT)/mk/core-$(CORE).mk

include $(MMIOT_ROOT)/mk/mmconfig.mk
include $(MMIOT_ROOT)/mk/slip.mk
include $(MMIOT_ROOT)/mk/mmutils.mk
include $(MMIOT_ROOT)/mk/littlefs.mk
include $(MMIOT_ROOT)/mk/freertos-common.mk
include $(MMIOT_ROOT)/mk/freertos-$(CORE).mk
include $(MMIOT_ROOT)/mk/morselib.mk
include $(MMIOT_ROOT)/mk/morsefirmware.mk
include $(MMIOT_ROOT)/mk/wpa_supplicant.mk
include $(MMIOT_ROOT)/mk/mbedtls.mk
include $(MMIOT_ROOT)/mk/mmipal.mk
include $(MMIOT_ROOT)/mk/mmpktmem.mk
include $(MMIOT_ROOT)/mk/$(IP_STACK).mk
include $(MMIOT_ROOT)/mk/mmregdb.mk
include $(MMIOT_ROOT)/mk/aws-shadow.mk
include $(MMIOT_ROOT)/mk/aws-fleet-provisioning.mk
include $(MMIOT_ROOT)/mk/tinycbor.mk
include $(MMIOT_ROOT)/mk/backoffAlgorithm.mk
include $(MMIOT_ROOT)/mk/coreMQTT.mk
include $(MMIOT_ROOT)/mk/coreMQTT-Agent.mk
include $(MMIOT_ROOT)/mk/coreJSON.mk
include $(MMIOT_ROOT)/mk/coreSNTP.mk
include $(MMIOT_ROOT)/mk/freertoslibs-common.mk
include $(MMIOT_ROOT)/mk/mqtt-agent-task.mk
include $(MMIOT_ROOT)/mk/aws-common.mk


MMIOT_INCLUDES += src

SRCS_H += $(addprefix $(MMIOT_ROOT)/,$(MMIOT_SRCS_H))
# A quick sanity check to see if we're missing any files that the Make targets depend on.
$(eval $(call check_for_files,$(SRCS_H)))

OBJS += $(patsubst $(APP_DIR)/%.S,$(BUILD_DIR)/%.o,$(patsubst $(APP_DIR)/%.s,$(BUILD_DIR)/%.o,$(SRCS_S)))
OBJS += $(patsubst $(APP_DIR)/%.c,$(BUILD_DIR)/%.o,$(SRCS_C))
OBJS += $(patsubst $(APP_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS_CPP))
OBJS += $(patsubst %.c,$(BUILD_DIR)/%.o,$(MMIOT_SRCS_C))
OBJS += $(patsubst %.S,$(BUILD_DIR)/%.o,$(patsubst %.s,$(BUILD_DIR)/%.o,$(MMIOT_SRCS_S)))

# Sanity check: every entry in OBJS must end in .o. A non-.o entry means one of
# the patsubst rules above didn't match -- typically a source whose path isn't
# rooted under its expected dir ($(APP_DIR), $(MMIOT_ROOT)) --
# which would otherwise surface later as a "no rule to make target" error.
# Building these may work, as they likely get passed to GCC when it is used as the linker
# and are compiled via the default GCC rule.
NON_OBJ_OBJS := $(filter-out %.o,$(OBJS))
ifneq ($(NON_OBJ_OBJS),)
$(error OBJS contains non-.o entries (source path likely not under its expected root): $(NON_OBJ_OBJS))
endif

LIBS += $(addprefix $(MMIOT_ROOT)/,$(MMIOT_LIBS))

CFLAGS += $(addprefix -I,$(INCLUDES))
CFLAGS += $(addprefix -I$(MMIOT_ROOT)/,$(MMIOT_INCLUDES))
CFLAGS += $(addprefix -D,$(BUILD_DEFINES))
CFLAGS += $(CSPECS)

# Add a build define with the hash of the filename (MMOSAL_FILEID).
ifeq ($(DISABLE_FILEID_GENERATION),)
FILEHASHES_LIST=$(BUILD_DIR)/filehashes.txt
CFLAGS += -DMMOSAL_FILEID=$(call uint32_hash,$<)
endif


ifeq ($(BUILDTYPE),debug)
# Debug builds
DEBUG_CFLAGS +=-Og
DEBUG_CFLAGS +=-g3
DEBUG_CFLAGS +=-gdwarf-5

# NOTE: DWARF >= Version 4 may require GDB 7.0 and -fvar-tracking-assignments for maximum benefit.
DEBUG_CFLAGS +=-fvar-tracking-assignments

DEBUG_BUILD_DEFINES += MMOSAL_TRACK_ALLOCATIONS

DEBUG_BUILD_DEFINES += ENABLE_MMOSAL_DEV_ASSERT

# Enable print, breakpoint, and, failing that, infinite loop in assertion handler
DEBUG_BUILD_DEFINES += HALT_ON_ASSERT

# Add step to hold the chip in reset during an assert
DEBUG_BUILD_DEFINES += RESET_MM_ON_HALT

CFLAGS += $(DEBUG_CFLAGS)
LINKFLAGS += $(DEBUG_LINKFLAGS)
BUILD_DEFINES += $(DEBUG_BUILD_DEFINES)
else
# Production builds
CFLAGS += -Os

# More user friendly log messages
CFLAGS += -DMMLOG_PREFIX_FMT="\"%c %8lu \""   # Note: can't use BUILD_DEFINES because of spaces
BUILD_DEFINES += "MMLOG_PREFIX_ARGS=lvl,mmosal_get_time_ms()"

endif
$(info Building for $(BUILDTYPE) in $(BUILD_DIR))

LINKER ?= $(CC)

LINKFLAG_PREFIX=-Wl,-T
LD_FILES += $(addprefix $(MMIOT_ROOT)/,$(BSP_LD_FILES))
LINKFLAGS += $(addprefix $(LINKFLAG_PREFIX),$(LD_FILES))

ELF_TO_MBIN = $(MMIOT_ROOT)/tools/buildsystem/convert-bin-to-mbin.py

-include $(APP_DIR)/app.mk

.PHONY: all
all: $(ELF_FILE)
bin: $(BIN_FILE)
mbin: $(MBIN_FILE)


.PHONY: clean
clean:
	-rm -r $(BUILD_DIR)



#
# Rules to compile/assemble sources in $(MMIOT_ROOT)
#
$(BUILD_DIR)/%.o: $(MMIOT_ROOT)/%.s $(SRCS_H)
	@echo "$(MSGPFX)Assembling $<"
	@mkdir -p $(dir $@)
	$(QUIET)$(AS) -o $@ -c $(CFLAGS) $<

$(BUILD_DIR)/%.o: $(MMIOT_ROOT)/%.S $(SRCS_H)
	@echo "$(MSGPFX)Assembling $<"
	@mkdir -p $(dir $@)
	$(QUIET)$(AS) -o $@ -c $(CFLAGS) $<

$(BUILD_DIR)/%.o: $(MMIOT_ROOT)/%.c $(SRCS_H)
	@echo "$(MSGPFX)Compiling $<"
	@mkdir -p $(dir $@)
	$(QUIET)$(CC) -o $@ -c $(CFLAGS) $(CONLYFLAGS) $(call file_cflags,$(patsubst $(MMIOT_ROOT)/%,%,$<)) $<

#
# Rules to compile/assemble sources in $(APP_DIR)
#
$(BUILD_DIR)/%.o: $(APP_DIR)/%.s $(SRCS_H)
	@echo "$(MSGPFX)Assembling $<"
	@mkdir -p $(dir $@)
	$(QUIET)$(CC) -o $@ -c $(CFLAGS) $(CONLYFLAGS) $(APP_CFLAGS) $<

$(BUILD_DIR)/%.o: $(APP_DIR)/%.S $(SRCS_H)
	@echo "$(MSGPFX)Assembling $<"
	@mkdir -p $(dir $@)
	$(QUIET)$(CC) -o $@ -c $(CFLAGS) $(CONLYFLAGS) $(APP_CFLAGS) $<

$(BUILD_DIR)/%.o: $(APP_DIR)/%.c $(SRCS_H)
	@echo "$(MSGPFX)Compiling $<"
	@mkdir -p $(dir $@)
	$(QUIET)$(CC) -o $@ -c $(CFLAGS) $(CONLYFLAGS) $(APP_CFLAGS) $<

$(BUILD_DIR)/%.o: $(APP_DIR)/%.cpp $(SRCS_H)
	@echo "$(MSGPFX)Compiling $<"
	@mkdir -p $(dir $@)
	$(QUIET)$(CXX) -o $@ -c $(CFLAGS) $(CPPFLAGS) $(APP_CFLAGS) $<


#
# Rules to link the executable and convert to other binary formats
#
$(ELF_FILE): $(OBJS) $(LIBS) $(LD_FILES) $(FILEHASHES_LIST)
	@echo "$(MSGPFX)Linking $@"
	$(QUIET)$(LINKER) -o $@ $(OBJS) $(CFLAGS) $(LINKFLAGS) $(LIBS)
# Adds debug index files to speed up GDB debugging
ifneq (,$(ENABLE_ELF_GDB_ADD_INDEX))
	@echo Adding .gdb_index to $(notdir $@)
	$(QUIET)OBJCOPY=$(OBJCOPY) $(TOOLCHAIN_BASE)gdb-add-index -dwarf-5 $@
endif

$(BIN_FILE): $(ELF_FILE)
	@echo "$(MSGPFX)Generating $@"
	$(QUIET)$(OBJCOPY) -Obinary $< $@

$(MBIN_FILE): $(ELF_FILE)
	@echo Convert $< to $@
	$(QUIET)$(ELF_TO_MBIN) -s -o $@ $<

ifeq ($(DISABLE_FILEID_GENERATION),)
# Generate a file contain a list of the file hashes
$(FILEHASHES_LIST): $(SRCS_C) $(addprefix $(MMIOT_ROOT)/,$(MMIOT_SRCS_C))
	@mkdir -p $(dir $@)
	@bash -c 'echo -e $(foreach src,$^,$(call uint32_hash,$(src)) $(src)\\n)' > $@
endif
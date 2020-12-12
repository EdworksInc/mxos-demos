ifeq ($(HOST_OS),Win32)
CRC := "$(MXOS_OS_PATH)/platform/MCU/mx1350/tools/crc/win/crc.exe"
else  # Win32
ifeq ($(HOST_OS),Linux32)
CRC := "$(MXOS_OS_PATH)/platform/MCU/mx1350/tools/crc/linux/crc"
else # Linux32
ifeq ($(HOST_OS),Linux64)
CRC := "$(MXOS_OS_PATH)/platform/MCU/mx1350/tools/crc/linux/crc"
else # Linux64
ifeq ($(HOST_OS),OSX)
CRC := "$(MXOS_OS_PATH)/platform/MCU/mx1350/tools/crc/osx/crc"
else # OSX
$(error not surport for $(HOST_OS))
endif # OSX
endif # Linux64
endif # Linux32
endif # Win32

OTA := "$(MXOS_OS_PATH)/platform/MCU/mx1350/tools/ota.py"

#bootloader
BOOT_BIN_FILE := $(MXOS_OS_PATH)/platform/MCU/mx1350/boot.bin
BOOT_OFFSET   := 0x0
BOOT_CFG_FILE := $(MXOS_OS_PATH)/module/$(MODULE)/cfg.bin
BOOT_CFG_OFFSET   := 0x9000

#application 
APP_OFFSET := 0x11000

OTA_BIN_OUTPUT_FILE := $(LINK_OUTPUT_FILE:$(LINK_OUTPUT_SUFFIX)=.ota$(BIN_OUTPUT_SUFFIX))
CRC_BIN_OUTPUT_FILE := $(LINK_OUTPUT_FILE:$(LINK_OUTPUT_SUFFIX)=_crc$(BIN_OUTPUT_SUFFIX))

$(OTA_BIN_OUTPUT_FILE):
	$(QUIET)$(OBJCOPY) -O binary -R .eh_frame -R .init -R .fini -R .comment -R .ARM.attributes $(STRIPPED_LINK_OUTPUT_FILE) $(BIN_OUTPUT_FILE) 
	$(CRC) $(BIN_OUTPUT_FILE) 0 0 0 0 > $(DEV_NULL)
	$(CP) $(CRC_BIN_OUTPUT_FILE) $(BIN_OUTPUT_FILE)
	$(RM) $(CRC_BIN_OUTPUT_FILE)
	$(PYTHON) $(OTA) $(BIN_OUTPUT_FILE)
	$(PYTHON) $(MXOS_OS_PATH)/makefiles/scripts/add_md5.py $(OTA_BIN_OUTPUT_FILE)

# Required to build Full binary file
GEN_COMMON_BIN_OUTPUT_FILE_SCRIPT:= $(SCRIPTS_PATH)/gen_common_bin_output_file.py

MXOS_ALL_BIN_OUTPUT_FILE :=$(LINK_OUTPUT_FILE:$(LINK_OUTPUT_SUFFIX)=.all$(BIN_OUTPUT_SUFFIX))

$(MXOS_ALL_BIN_OUTPUT_FILE):$(OTA_BIN_OUTPUT_FILE) cfg.bin
	$(QUIET)$(call MKDIR, $(BUILD_DIR)/eclipse_debug/)
	$(QUIET)$(CP) $(MXOS_OS_PATH)/platform/MCU/$(HOST_MCU_FAMILY)/$(HOST_MCU_FAMILY).jdebug $(BUILD_DIR)/eclipse_debug/last_built.jdebug
	$(QUIET)$(RM) $(MXOS_ALL_BIN_OUTPUT_FILE)
	$(CP) cfg.bin $(BOOT_CFG_FILE)
	$(RM) cfg.bin
	$(PYTHON) $(GEN_COMMON_BIN_OUTPUT_FILE_SCRIPT) -o $(MXOS_ALL_BIN_OUTPUT_FILE) -f $(BOOT_OFFSET) $(BOOT_BIN_FILE)    
	$(PYTHON) $(GEN_COMMON_BIN_OUTPUT_FILE_SCRIPT) -o $(MXOS_ALL_BIN_OUTPUT_FILE) -f $(BOOT_CFG_OFFSET) $(BOOT_CFG_FILE) 
	$(PYTHON) $(GEN_COMMON_BIN_OUTPUT_FILE_SCRIPT) -o $(MXOS_ALL_BIN_OUTPUT_FILE) -f $(APP_OFFSET)  $(BIN_OUTPUT_FILE)

cfg.bin:
	$(CC) -I $(MXOS_OS_PATH)/platform/MCU/mx1350/ -c $(MXOS_OS_PATH)/module/$(MODULE)/boot_cfg.c -o boot_cfg.o
	$(OBJCOPY) -O binary boot_cfg.o cfg.bin
	$(QUIET)$(RM) boot_cfg.o
	
download:  $(OTA_BIN_OUTPUT_FILE) 
	$(eval IMAGE_SIZE := $(shell $(PYTHON) $(IMAGE_SIZE_SCRIPT) $(BIN_OUTPUT_FILE)))
	$(QUIET)$(ECHO) Downloading applcation, $(BIN_OUTPUT_FILE) size: $(IMAGE_SIZE) bytes... 
	$(PYTHON) mxos/makefiles/scripts/flash_alg_progressbar/flash_alg_write_arm9.py -o $(OPENOCD_FULL_NAME) -d $(JTAG) -f $(BIN_OUTPUT_FILE) -a 0x11000 -m $(HOST_OPENOCD)


total:
	@:

EXTRA_POST_BUILD_TARGETS += $(MXOS_ALL_BIN_OUTPUT_FILE) $(OTA_BIN_OUTPUT_FILE)


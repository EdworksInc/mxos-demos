USER_BIN_DIR=./mxos/platform/MCU/mx1300/image

BOOT_BIN_OUTPUT_FILE := $(USER_BIN_DIR)/bootloader.bin
PARTITION_BIN_OUTPUT_FILE := $(USER_BIN_DIR)/partition.bin
OTA_HEAD_BIN_OUTPUT_FILE := $(USER_BIN_DIR)/ota_head.bin
APP_BIN_FILE := $(OUTPUT_DIR)/binary/$(CLEANED_BUILD_STRING).bin
ATE_BIN_OUTPUT_FILE := $(USER_BIN_DIR)/ate.bin


ifneq (total,$(findstring total,$(MAKECMDGOALS)))
download: 
	$(eval IMAGE_SIZE := $(shell $(PYTHON) $(IMAGE_SIZE_SCRIPT) $(OTA_HEAD_BIN_OUTPUT_FILE)))
	$(QUIET)$(ECHO) Downloading ota_head, size: $(IMAGE_SIZE) bytes... 
	$(PYTHON) mxos/makefiles/scripts/flash_alg_progressbar/flash_alg_write.py -o $(OPENOCD_FULL_NAME) -d $(JTAG) -f $(OTA_HEAD_BIN_OUTPUT_FILE) -a 0x14000 -m mx1300

	$(eval IMAGE_SIZE := $(shell $(PYTHON) $(IMAGE_SIZE_SCRIPT) $(APP_BIN_FILE)))
	$(QUIET)$(ECHO) Downloading applcation, size: $(IMAGE_SIZE) bytes... 
	$(PYTHON) mxos/makefiles/scripts/flash_alg_progressbar/flash_alg_write.py -o $(OPENOCD_FULL_NAME) -d $(JTAG) -f $(APP_BIN_FILE) -a 0x20000 -m mx1300
else
download:
	$(eval IMAGE_SIZE := $(shell $(PYTHON) $(IMAGE_SIZE_SCRIPT) $(PARTITION_BIN_OUTPUT_FILE)))
	$(QUIET)$(ECHO) Downloading partition, size: $(IMAGE_SIZE) bytes... 
	$(PYTHON) mxos/makefiles/scripts/flash_alg_progressbar/flash_alg_write.py -o $(OPENOCD_FULL_NAME) -d $(JTAG) -f $(PARTITION_BIN_OUTPUT_FILE) -a 0x00 -m mx1300
	
	$(eval IMAGE_SIZE := $(shell $(PYTHON) $(IMAGE_SIZE_SCRIPT) $(BOOT_BIN_OUTPUT_FILE)))
	$(QUIET)$(ECHO) Downloading boot, size: $(IMAGE_SIZE) bytes... 
	$(PYTHON) mxos/makefiles/scripts/flash_alg_progressbar/flash_alg_write.py -o $(OPENOCD_FULL_NAME) -d $(JTAG) -f $(BOOT_BIN_OUTPUT_FILE) -a 0x4000 -m mx1300
	
	$(eval IMAGE_SIZE := $(shell $(PYTHON) $(IMAGE_SIZE_SCRIPT) $(OTA_HEAD_BIN_OUTPUT_FILE)))
	$(QUIET)$(ECHO) Downloading ota_head, size: $(IMAGE_SIZE) bytes... 
	$(PYTHON) mxos/makefiles/scripts/flash_alg_progressbar/flash_alg_write.py -o $(OPENOCD_FULL_NAME) -d $(JTAG) -f $(OTA_HEAD_BIN_OUTPUT_FILE) -a 0x14000 -m mx1300

	$(eval IMAGE_SIZE := $(shell $(PYTHON) $(IMAGE_SIZE_SCRIPT) $(APP_BIN_FILE)))
	$(QUIET)$(ECHO) Downloading app, size: $(IMAGE_SIZE) bytes... 
	$(PYTHON) mxos/makefiles/scripts/flash_alg_progressbar/flash_alg_write.py -o $(OPENOCD_FULL_NAME) -d $(JTAG) -f $(APP_BIN_FILE) -a 0x20000 -m mx1300
	
	$(eval IMAGE_SIZE := $(shell $(PYTHON) $(IMAGE_SIZE_SCRIPT) $(ATE_BIN_OUTPUT_FILE)))
	$(QUIET)$(ECHO) Downloading ate, size: $(IMAGE_SIZE) bytes... 
	$(PYTHON) mxos/makefiles/scripts/flash_alg_progressbar/flash_alg_write.py -o $(OPENOCD_FULL_NAME) -d $(JTAG) -f $(ATE_BIN_OUTPUT_FILE) -a 0x110000 -m mx1300
endif

total:
	@:


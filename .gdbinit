set remotetimeout 20 
shell start /B mxos\makefiles\OpenOCD\openocd\Win32\openocd_mxos.exe -s ./ -f ./mxos/makefiles/OpenOCD/interface/jlink_swd.cfg -f ./mxos/makefiles/OpenOCD//.cfg -f ./mxos/makefiles/OpenOCD//_gdb_jtag.cfg -l ./build/openocd_log.txt 

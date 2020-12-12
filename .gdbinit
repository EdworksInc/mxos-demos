set remotetimeout 20 
shell start /B mxos\makefiles\OpenOCD\openocd\Win32\openocd_mxos.exe -s ./ -f ./mxos/makefiles/OpenOCD/interface/jlink_swd.cfg -f ./mxos/makefiles/OpenOCD/mx1290/mx1290.cfg -f ./mxos/makefiles/OpenOCD/mx1290/mx1290_gdb_jtag.cfg -l ./build/openocd_log.txt 

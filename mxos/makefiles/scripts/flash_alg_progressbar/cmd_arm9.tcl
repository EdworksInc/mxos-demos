set CMD_READ  0
set CMD_WRITE 1
set CMD_ERASE 2
set CMD_CRC   3
set CMD_UNLOCK 4

proc erase { addr size } {

    mww $::FLASH_ALG_CMD_LOC $::CMD_ERASE
    mww $::FLASH_ALG_ARG0_LOC $addr
    mww $::FLASH_ALG_ARG1_LOC $size

    flash_alg_cmd_run 10000
}

proc unlock {  } {
    mww $::FLASH_ALG_CMD_LOC $::CMD_UNLOCK

    flash_alg_cmd_run 1000
}

proc write { file addr } {

    set size [file size $file]
    set remain $size
    while {$remain > 0} {
        set n $($remain > $::FLASH_ALG_BUF_SIZE ? $::FLASH_ALG_BUF_SIZE : $remain)
        mww $::FLASH_ALG_CMD_LOC $::CMD_WRITE
        mww $::FLASH_ALG_ARG0_LOC $addr
        mww $::FLASH_ALG_ARG1_LOC $n
        load_image_bin $file $($size - $remain) $::FLASH_ALG_BUF_LOC $n
        set remain $($remain - $n)
        set addr $($addr + $n)

        flash_alg_cmd_run 1000
        puts "0x[format %x $($size - $remain)]"
    }
}

proc read { file addr size } {
    exec echo -n > $file

    set remain $size
    set tmpfile "tmp.bin"
    while {$remain > 0} {
        set n $($remain > $::FLASH_ALG_BUF_SIZE ? $::FLASH_ALG_BUF_SIZE : $remain)
        mww $::FLASH_ALG_CMD_LOC $::CMD_READ
        mww $::FLASH_ALG_ARG0_LOC $addr
        mww $::FLASH_ALG_ARG1_LOC $n
        set remain $($remain - $n)
        set addr $($addr + $n)

        flash_alg_cmd_run 1000

        dump_image $tmpfile $::FLASH_ALG_BUF_LOC $n
        exec cat $tmpfile >> $file
        exec rm $tmpfile
    }
}

proc crc { addr size } {
    
    mww $::FLASH_ALG_CMD_LOC $::CMD_CRC
    mww $::FLASH_ALG_ARG0_LOC $addr
    mww $::FLASH_ALG_ARG1_LOC $size

    flash_alg_cmd_run 1000

    puts "0x[format %x [memread32 $::FLASH_ALG_BUF_LOC]]"
}

proc writefile { file addr } {

    set size [file size $file]
    set remain $size
    unlock 
    
    erase $addr $size
    
    while {$remain > 0} {
        set n $($remain > $::FLASH_ALG_BUF_SIZE ? $::FLASH_ALG_BUF_SIZE : $remain)
		
		set walign $($addr & ~(0x1000 - 1))
		if { $walign < $addr } {
			set wlen $($addr+$n-$walign)
			if { $wlen > $::FLASH_ALG_BUF_SIZE } {
				set n $($walign+$::FLASH_ALG_BUF_SIZE-$addr)
			}
		}
        mww $::FLASH_ALG_CMD_LOC $::CMD_WRITE
        mww $::FLASH_ALG_ARG0_LOC $addr
        mww $::FLASH_ALG_ARG1_LOC $n

        load_image_bin $file $($size - $remain) $::FLASH_ALG_BUF_LOC $n
        set remain $($remain - $n)
        set addr $($addr + $n)

        flash_alg_cmd_run 1000
        puts "0x[format %x $($size - $remain)]"
    }
}

proc readfile { file addr size } {
    read $file $addr $size
}
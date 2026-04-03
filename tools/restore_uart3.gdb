# Restore PB10=AF PP 50MHz, PB11=input floating
set $crh = *(unsigned int*)0x40010C04
set *(unsigned int*)0x40010C04 = ($crh & ~(0xFu<<8) & ~(0xFu<<12)) | (0xBu<<8) | (0x4u<<12)
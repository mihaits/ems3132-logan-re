
//////// boot_ramcode_entry @ 00e000  size 1
// callers: 00269c 0024cc

/* WARNING: Control flow encountered bad instruction data */
/* [med/b03] RAM 0xE000 entry of flash program/erase routine copied from boot 0x2FC0/0x30F8 by
   0x24CC/0x269C; no bytes in image */

void boot_ramcode_entry(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}



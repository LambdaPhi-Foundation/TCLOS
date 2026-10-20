#include <intrin.h>
#include "D:\Programs\tclos\uefi.h"

#define COM1 0x3f8
static void ser_int(void) {
	__outbyte(COM1+1, 0); __outbyte(COM1+3, 0x80);
	__outbyte(COM1+0, 1); __outbyte(COM1+1, 0);
	__outbyte(COM1+3, 3); __outbyte(COM1+2, 0xC7); __outbyte(COM1+4, 0x0B);
	
}

static void ser_putc(char c) {while (!(__inbyte(COM1+5) & 0x20)); __outbyte(COM1, (unsigned char)c); }
static void ser_puts(const char *s) { for (; *s; s++) { if (*s == '\n') ser_putc('\r'); ser_putc(*s); } }
static void ser_hex(u64 v) {
	static const char d[] = "0123456789abcdef";
	ser_puts("0x"); for (int i = 60; i >= 0; i -= 4) ser_putc(d[(v >> i) & 0xf]);	
}

static void hang(void) { _disable(); for(;;) __halt(); }

static u8 mmap_buf[64 * 1024];

EFI_STATUS efi_main(EFI_HANDLE im, EFI_SYSTEM_TABLE *st) {
	EFI_BOOT_SERVICES *bs = st->BootServices;
	UINTN size, key, dsz; u32 dver; EFI_STATUS s = 1ULL << 63;

	ser_int();
	ser_puts("TCLOS: boot\n");
	bs->SetWatchdogTimer(0, 0, 0, 0);

	for (int i = 0; i < 4 && EFI_ERROR(s); i++) {
		size = sizeof(mmap_buf);
		if (EFI_ERROR(bs->GetMemoryMap(&size, (EFI_MEMORY_DESCRIPTOR *)mmap_buf, &key, &dsz, &dver))) {
			ser_puts("GetMemoryMap failed\n"); hang(); 
		}

		s = bs->ExitBootServices(img, key);
	}

	if (EFI_ERROR(s)) { ser_puts("ExitBootServices failed\n"); hang(); }

	_disable();
	ser_puts("TCL: boot services exited, descriptor: "); ser_hex(size/dsz); ser_puts("\n");
	hang();
	return 0;	
}

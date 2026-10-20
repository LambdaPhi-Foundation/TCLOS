#pragma once

typedef unsigned char u8; typedef unsigned short u16;
typedef unsigned int u32; typedef unsigned long long u64;
typedef u64 UINTN, EFI_STATUS; typedef void *EFI_HANDLE; typedef u16 CHAR16;

#define EFIAPI
#define EFI_ERROR(s) (((EFI_STATUS)(s)) & (1ULL << 63))

typedef struct {
	u64 Signature;
	u32 Revision, HeaderSize, CRC32, Reserved;
} EFI_TABLE_HEADER

typedef struct EFI_STO EFI_STO;

struct EFI_STO {
	void *Reset;
	EFI_STATUS (EFIAPI *OutputString)(EFI_STO *, CHAR16 *);
	void *TestString, *QueryMode, *SetMode, *SetAttribute;
	EFI_STATUS (EFIAPI *ClearScreen)(EFI_STO *);
	void *SetCursorPosition, *EnableCursor, *Mode;
	
};

typedef struct { u32 Type; u32 Pad; u64 PhysicalStart, VirtualStart, NumberOfPages, Attributes; } EFI_MEMORY_DESCRIPTOR;

typedef struct {
	EFI_TABLE_HEADER Hdr;
	void *RaiseTPL, *RestoreTPL, *AllocatePages, *Freepages;
	EFI_STATUS (EFIAPI *GetMemoryMap)(UINTN *, EFI_MEMORY_DESCRIPTOR *, UINTN *, UINTN *, u32 *);
	void *AllocatePool, *FreePool, *CreateEvent, *SetTimer, *WaitForEvent, *SignalEvent,
		*CloseEvent, *CheckEvent, *InstallProtocolInterface, *ReinstallProtocolInterface,
		*UninstallProtocolInterface, *HandleProtocol, *Reserved, *RegisterProtocolNotify,
		*Locatehandle, *LocateDevicePath, *InstallConfigurationTable, *LoadImage,
		*StartImage, *Exit, *UnloadImage;
	EFI_STATUS (EFIAPI *ExitBootServices)(EFI_HANDLE, UINTN);
	void *GetNextMonotonicCount, *Stall;
	EFI_STATUS (EFIAPI *SetWatchdogTimer)(UINTN, u64, UINTN, CHAR16 *);
} EFI_BOOT_SERVICES;

typedef struct {
	EFI_TABLE_HEADER Hdr;
	CHAR16 *FirmwareVendor; u32 FirmwareRevision;
	EFI_HANDLE ConsoleInHandle; void *ConIn;
	EFI_HANDLE ConsoleOutHandle; EFI_STO *ConOut;
	EFI_HANDLE StandardErrorHandle; EFI_STO *StdErr;
	void *RuntimeServices; EFI_BOOT_SERVICES *BootServices;
	UINTN NumberOfTableEntires; void *ConfigurationTable;
} EFI_SYSTEM_TABLE;









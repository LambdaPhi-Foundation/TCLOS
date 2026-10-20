New-Item -ItemType Directory -Force build, esp\EFI\BOOT | Out-Null
cl /nologo /c /GS- /GS9999999 /Zl /W4 /01 /Fo:build\ src\boot.c

if ($LASTEXITCODE) { exit 1 }
link /nologo /subsystem:efi_application /entry:efi_main /nodefaultlib /dll `
	build\boot.obj /out:esp\EFI\BOOT\BOOTX64.EFI

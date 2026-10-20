$q = "C:\Program Files\qemu"
if (!(Test-path vars.fd) -or (Get-Item vars.fd).Length -eq 0) { Copy-Item "$q\share\edk2-i386-vars.fd" vars.fd -Force }

& "$q\qemu-system-x86_64.exe" `
	-machine q35 -m 512 `
	-drive "if=pflash,format=raw,readonly=on,file=$q\share\edk2-x86_64-code.fd" `
	-drive "if=pflash,format=raw,file=vars.fd" `
	-drive "format=raw,file=fat:rw:esp" `
	-serial stdio


	

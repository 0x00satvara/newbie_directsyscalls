extern NtAllocateVirtualMemorySSN:DWORD
extern NtOpenProcessSSN:DWORD

.code

AsAllocateVirtualMemory proc
		mov r10, rcx
		mov eax, NtAllocateVirtualMemorySSN
		syscall
		ret
AsAllocateVirtualMemory endp

AsOpenProcess proc
		mov r10, rcx
		mov eax, NtOpenProcessSSN
		syscall
		ret
AsOpenProcess endp
end

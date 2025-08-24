#include "../includes/syscalls.h"
#include <stdio.h>

DWORD NtAllocateVirtualMemorySSN;
DWORD NtOpenProcessSSN;

NTSTATUS NtOpenProcess(
    OUT PHANDLE             ProcessHandle,
    IN ACCESS_MASK          AccessMask,
    IN POBJECT_ATTRIBUTES   ObjectAttributes,
    IN PCLIENT_ID           ClientId
) {
    void* func_address = FuncAddr(DllBase(NTDLL), "NtOpenProcess");
    if (!func_address) {
        printf("failed to locate NtOpenProcess syscall\n");
        return (NULL);
    }
    NtOpenProcessSSN = (DWORD)((unsigned char*)func_address + 4)[0];
    AsOpenProcess(ProcessHandle, AccessMask, ObjectAttributes, ClientId);
}

NTSTATUS  NtAllocateVirtualMemory(
    HANDLE ProcessHandle,
    PVOID* BaseAddress,
    ULONG_PTR ZeroBits,
    PSIZE_T RegionSize,
    ULONG AllocationType,
    ULONG Protect
) {
    void* func_address = FuncAddr(DllBase(NTDLL), "NtAllocateVirtualMemory");
    if (!func_address) {
        printf("failed to locate NtAllocateVirtualMemory syscall\n");
        return (NULL);
    }
    NtAllocateVirtualMemorySSN = (DWORD)((unsigned char*)func_address + 4)[0];
    AsAllocateVirtualMemory(ProcessHandle, BaseAddress, ZeroBits, RegionSize, AllocationType, Protect);
}
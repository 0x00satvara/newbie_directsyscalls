#ifndef SYSCALLS_H
#define SYSCALLS_H

#include "extracter.h"

typedef CLIENT_ID* PCLIENT_ID;

extern NTSTATUS AsOpenProcess(
    OUT PHANDLE             ProcessHandle,
    IN ACCESS_MASK          AccessMask,
    IN POBJECT_ATTRIBUTES   ObjectAttributes,
    IN PCLIENT_ID            ClientId
);

extern NTSTATUS  AsAllocateVirtualMemory(
    HANDLE ProcessHandle,
    PVOID* BaseAddress,
    ULONG_PTR ZeroBits,
    PSIZE_T RegionSize,
    ULONG AllocationType,
    ULONG Protect
);

#endif
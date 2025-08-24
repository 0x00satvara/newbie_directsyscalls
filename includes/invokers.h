#ifndef INVOKERS_H
#define INVOKERS_H

#include "extracter.h"

typedef CLIENT_ID* PCLIENT_ID;

NTSTATUS NtOpenProcess(
    OUT PHANDLE             ProcessHandle,
    IN ACCESS_MASK          AccessMask,
    IN POBJECT_ATTRIBUTES   ObjectAttributes,
    IN PCLIENT_ID            ClientId
);

NTSTATUS  NtAllocateVirtualMemory(
    HANDLE ProcessHandle,
    PVOID* BaseAddress,
    ULONG_PTR ZeroBits,
    PSIZE_T RegionSize,
    ULONG AllocationType,
    ULONG Protect
);

#endif
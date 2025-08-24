#ifndef EXRACTER_H
#define EXTRACTER_H

#include <Windows.h>
#include <winternl.h>

#define NTDLL 2
#define KERNEL32 3
#define KERNELBASE 4

void* DllBase(int dll_id);
void* FuncAddr(void* DllBase, const char* funcname);

#endif
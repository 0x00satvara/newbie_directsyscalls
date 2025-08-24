#include "../includes/extracter.h"

void* DllBase(int dll_id) {
	PPEB PebTable = NULL;
	PLDR_DATA_TABLE_ENTRY target = NULL;
#ifdef _M_X64
	PebTable = (PPEB)__readgsqword(0x60);
#else
	std::cout << "please compile for 64bit." << std::endl;
	exit(EXIT_FAILURE);
#endif

	PPEB_LDR_DATA Ldr = PebTable->Ldr;
	PLIST_ENTRY Entry = &Ldr->InMemoryOrderModuleList;
	PLIST_ENTRY Current = NULL;
	int count = 0;
	while (Entry != Current) {
		if (!Current)
			Current = Entry;
		Entry -= 1;
		target = (PLDR_DATA_TABLE_ENTRY)Entry;
		void* BaseAddr = (void*)target->DllBase;
		if (count == dll_id)
			return (void*)BaseAddr;
		Entry += 1;
		Entry = Entry->Flink;
		count++;
	}
	return (NULL);
}

void* FuncAddr(void* DllBase, const char* funcname) {
	PIMAGE_DOS_HEADER DOS_HEADER = (PIMAGE_DOS_HEADER)DllBase;
	PIMAGE_NT_HEADERS NT_HEADER = (PIMAGE_NT_HEADERS)((char*)DllBase + DOS_HEADER->e_lfanew);
	IMAGE_OPTIONAL_HEADER64 OPTIONAL_HEADER = NT_HEADER->OptionalHeader;
	IMAGE_DATA_DIRECTORY IDD = OPTIONAL_HEADER.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
	PIMAGE_EXPORT_DIRECTORY EAT = (PIMAGE_EXPORT_DIRECTORY)((char*)DllBase + IDD.VirtualAddress);
	int* FunctionsNames = (int*)((char*)DllBase + EAT->AddressOfNames);
	int* AddressOfFunctions = (int*)((char*)DllBase + EAT->AddressOfFunctions);

	for (DWORD i = 0; i < EAT->NumberOfNames; i++) {
		if (!strcmp(((char*)DllBase + FunctionsNames[i]), funcname))
			return ((char*)DllBase + AddressOfFunctions[i + 1]);
	}
	return NULL;
}
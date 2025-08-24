#include "../includes/invokers.h"

int main(void) {
	PVOID allocBuffer = NULL;
	SIZE_T buffSize = 0x1000;
	//HANDLE hprocess = OpenProcess(PROCESS_ALL_ACCESS, PROCESS_ALL_ACCESS, 7364);
	//if (!hprocess) {
	//	printf("error getting handle to brave\n");
	//	return (1);
	//}
	ACCESS_MASK masker= NULL;
	POBJECT_ATTRIBUTES opb_att = NULL;
	PCLIENT_ID id = NULL;
	//NtOpenProcess(NULL, masker, opb_att, id);
	NtAllocateVirtualMemory((HANDLE)-1, (PVOID*)&allocBuffer, (ULONG_PTR)0, &buffSize, (ULONG)(MEM_COMMIT | MEM_RESERVE), PAGE_EXECUTE_READWRITE);
}
#include <stdio.h>
#include <windows.h>
#include <tlhelp32.h>
#include <psapi.h>

BOOL isProcessExist(DWORD PID) {
	HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, PID);
	if (hProcess) {
		CloseHandle(hProcess);
		return TRUE;
	}
	
	printf("[!] OpenProcess failed with error: %ld\n", GetLastError());
	return FALSE;
}

BOOL getDLLs(DWORD PID) {
	MODULEENTRY32 ME;
	ZeroMemory(&ME, sizeof(MODULEENTRY32));
	ME.dwSize = sizeof(MODULEENTRY32);

	if (!isProcessExist(PID)) {
		printf("[-] process with PID <%ld> does not exist\n", PID);
		return FALSE;
	}

	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, PID);
	if (hSnapshot == INVALID_HANDLE_VALUE) {
		printf("[-] CreateToolhelp32Snapshot failed. Error: %ld\n", GetLastError());
		return FALSE;
	}

	if (!Module32First(hSnapshot, &ME)) {
		printf("Module32First failed. Error: %ld\n", GetLastError());
		goto _CLEANUP;
	}

	do {
		wprintf(L"\t_[%s] [%s]\n", ME.szModule, ME.szExePath);
	} while (Module32Next(hSnapshot, &ME));

_CLEANUP:
	if (hSnapshot) {
		CloseHandle(hSnapshot);
	}
	hSnapshot = NULL;

	ZeroMemory(&ME, sizeof(MODULEENTRY32));

	return TRUE;
}

//BOOL getDLLPsapi(DWORD PID) {
//	HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, PID);
//	if (!hProcess) {
//		printf("[-] OpenProcess failed. Error: %ld\n", GetLastError());
//		return FALSE;
//	}
//
//	HMODULE hModules[1024];
//	DWORD cbNeeded;
//
//	if (EnumProcessModules(hProcess, hModules, sizeof(hModules), &cbNeeded)) {
//		//printf("[+] found %lu modules\n", cbNeeded / sizeof(HMODULE));
//		for (DWORD i = 0; i < cbNeeded / sizeof(HMODULE); i++) {
//			WCHAR szModule[MAX_PATH];
//			if (GetModuleFileNameExW(hProcess, hModules[i], szModule, MAX_PATH)) {
//				WCHAR szModuleName[MAX_PATH];
//				if (GetModuleBaseNameW(hProcess, hModules[i], szModule, MAX_PATH)) {
//					wprintf(L"0x%p %-30s %s\n", hModules[i], szModuleName, szModule);
//				}
//			}
//		}
//
//	}
//	else {
//		printf("EnumProcessModule failed. Error: %ld\n", GetLastError());
//	}
//
//	CloseHandle(hProcess);
//
//	return TRUE;
//}

int main() {
	DWORD PID = 0;
	printf("Input PID: ");
	scanf_s("%lu", &PID);

	getDLLs(PID);
	//getDLLPsapi(PID);

	return EXIT_SUCCESS;
}
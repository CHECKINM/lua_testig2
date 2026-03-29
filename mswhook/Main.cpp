#include <cstring>
#include <future>
#include <process.h>
#include <Windows.h>
#include <iostream>
#include "detours.h"
#include <fstream> 
#include <filesystem>
#include <sstream>

#pragma comment (lib, "detours.lib")
uintptr_t moduleBase = (uintptr_t)GetModuleHandleA("xlua.dll");
static FILE* file = NULL;
#define CREATE_HOOK(Detour, Original) DetourTransactionBegin(); DetourUpdateThread(GetCurrentThread()); DetourAttach(&(void*&)Original, Detour); DetourTransactionCommit();
#define REMOVE_HOOK(Detour, Original) DetourTransactionBegin(); DetourUpdateThread(GetCurrentThread()); DetourDetach(&(void*&)Original, Detour); DetourTransactionCommit();

typedef void (*luaFunc_t)(__int64 lua_State, const char* chunk, size_t sz, const char* chunkname);
static inline luaFunc_t origin_luaFunc;

void luaFunc(__int64 lua_State, const char* chunk, size_t sz, const char* chunkname) {
	if (std::string(chunkname) != "chunk")
	{

		std::string dump_script_path = "C:\\Dump\\" + std::string(chunkname) + ".lua";
		std::string my_script_path = "C:\\GameScript\\" + std::string(chunkname) + ".lua";

		//std::ofstream file(dump_script_path, std::ios::binary);
		//if (file.is_open())
		//{
		//	file.write(chunk, sz);
		//	std::cout << L"Dump script at " << dump_script_path << std::endl;
		//}

		FILE* file = std::fopen(dump_script_path.c_str(), "wb");
		if (file != nullptr) {
			std::fwrite(chunk, 1, sz, file);
			std::fclose(file);
			std::cout << L"Dump script at " << dump_script_path << std::endl;
		}
		/*
		FILE* sFile = std::fopen(my_script_path.c_str(), "rb");
		if (sFile != nullptr) {
			std::fseek(sFile, 0, SEEK_END);
			long file_size = std::ftell(sFile);
			std::fseek(sFile, 0, SEEK_SET);

			char* luaScriptBuffer = new char[file_size + 1];
			std::fread(luaScriptBuffer, 1, file_size, sFile);
			std::fclose(sFile);
			luaScriptBuffer[file_size] = '\0';

			printf("Script Path : %s\n", my_script_path.c_str());
			printf("Script Origin Size : %zu\n", sz);
			printf("Script New Size : %ld\n", file_size);
			printf("Lua Script Content:%s\n", luaScriptBuffer);

			origin_luaFunc(lua_State, luaScriptBuffer, file_size + 1, chunkname);

			//delete[] luaScriptBuffer;
			return;
		}
		*/
		/*
		std::ifstream readFile(my_script_path.c_str(), std::ios::binary | std::ios::ate);
		if (readFile.is_open()) {
		//	// Determine the file size
			readFile.seekg(0, std::ios::end);
			std::size_t file_size = readFile.tellg();
			readFile.seekg(0, std::ios::beg);
			char* luaScriptBuffer = new char[file_size + 1];
			// Read the whole file into a string
			std::string luaScript(file_size + 1, '\0');

			readFile.read(&luaScript[0], file_size + 1);
			printf("Script Path : %s\n", my_script_path.c_str());
			printf("Script Origin Size : %d\n", sz);
			printf("Script New Size : %d\n", file_size);
			memcpy(&luaScript[0], &luaScript[0], luaScript.length());
			origin_luaFunc(lua_State, &luaScript[0], luaScript.length() + 1, chunkname);

			//readFile.close();  // Close the file after reading
			return;
		}
		*/
		/*
		FILE* sFile = std::fopen(my_script_path.c_str(), "rb");
		if (sFile != nullptr) {
			std::fseek(sFile, 0, SEEK_END);
			long file_size = std::ftell(sFile);
			std::fseek(sFile, 0, SEEK_SET);

			char* luaScriptBuffer = new char[file_size + 1];
			std::fread(luaScriptBuffer, 1, file_size, sFile);
			std::fclose(sFile);

			printf("Script Path : %s\n", my_script_path.c_str());
			printf("Script Origin Size : %ld\n", file_size + 1);
			printf("Script Origin Content : %s\n", luaScriptBuffer);

			// 여기서는 memcpy가 필요 없으므로 주석 처리
			// memcpy(luaScriptBuffer, luaScriptBuffer, file_size + 1);

			origin_luaFunc(lua_State, luaScriptBuffer, file_size + 1, chunkname);
			delete[] luaScriptBuffer;  // 메모리 해제

			return;
		}
		*/
		/*
		std::ifstream readFile(my_script_path.c_str(), std::ios::binary | std::ios::ate);
		if (readFile.is_open()) {
			// 파일 크기 확인
			readFile.seekg(0, std::ios::end);
			std::size_t file_size = readFile.tellg();
			readFile.seekg(0, std::ios::beg);

			// 파일 크기에 맞게 메모리 할당
			std::string luaScript(file_size + 1, '\0');
			char* luaScriptBuffer = new char[file_size + 1];
			luaScriptBuffer[file_size] = '\0';

			// 파일 내용 읽기
			readFile.read(&luaScript[0], file_size);

			// 디버깅 출력
			printf("Script Path: %s\n", my_script_path.c_str());
			printf("Script Origin Size: %zu\n", file_size);
			printf("Script New Size: %s\n", luaScriptBuffer);

			// 메모리 복사
			memcpy(luaScriptBuffer, &luaScript[0], file_size + 1);

			// origin_luaFunc 호출
			origin_luaFunc(lua_State, luaScriptBuffer, file_size + 1, chunkname);

			// 메모리 해제
			delete[] luaScriptBuffer;

			// 파일 닫기
			readFile.close();

			return;
		}
		*/

		




	}
	return origin_luaFunc(lua_State, chunk, sz, chunkname);
}

void main(HMODULE hModule)
{

	while (true)
	{
		moduleBase = (uintptr_t)GetModuleHandleA("xlua.dll");
		if (moduleBase)
			break;
	}
	printf("HookAddr : %llx\n", moduleBase + 0x97CE);
	origin_luaFunc = (luaFunc_t)(moduleBase + 0x97CE);

	CREATE_HOOK(luaFunc, origin_luaFunc);

	/*************************************************/



	while (true)
	{
		if (GetAsyncKeyState(VK_END))
		{
			break;
		}
	}

	REMOVE_HOOK(luaFunc, origin_luaFunc);
	fclose(file);
	FreeConsole();
	FreeLibraryAndExitThread(hModule, 0);
}

extern "C" __declspec(dllexport)
BOOL WINAPI DllMain(HMODULE hModule, DWORD dwReason, LPVOID lpReserved) {
	switch (dwReason)
	{
	case DLL_PROCESS_ATTACH:
		AllocConsole();
		freopen_s(&file, "CONOUT$", "w", stdout);
		_beginthread((_beginthread_proc_type)main, 0, hModule);

		//main();
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
		break;
	case DLL_PROCESS_DETACH:
		fclose(file);
		FreeConsole();
		break;
	}
	return true;
}

extern "C" __declspec(dllexport) int NextHook(int code, WPARAM wParam, LPARAM lParam) {
	return CallNextHookEx(NULL, code, wParam, lParam);
}
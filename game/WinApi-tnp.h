/*
 *  TNP Win32 import shim - generated from the original tnp.exe import table.
 *  Generated: 2026-10-08
 */

#if !defined(_WINAPI_TNP_H_INCLUDED_)
#define _WINAPI_TNP_H_INCLUDED_

#include "platform.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint32_t CCALL AllocConsole_c(void);
uint32_t CCALL auxGetDevCapsA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL auxGetNumDevs_c(void);
uint32_t CCALL auxGetVolume_c(uint32_t a0, uint32_t a1);
/* TNP-RuntimeGlue.c: call a guest stdcall procedure (guest address, argument count, guest-value arguments) */
uint32_t CCALL TNP_CallGuest(uint32_t func, unsigned int nargs, const uint32_t *args);

uint32_t CCALL auxSetVolume_c(uint32_t a0, uint32_t a1);
uint32_t CCALL AVIFileExit_c(void);
uint32_t CCALL AVIFileInit_c(void);
uint32_t CCALL AVIStreamInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL AVIStreamLength_c(uint32_t a0);
uint32_t CCALL AVIStreamOpenFromFileA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL AVIStreamRead_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
uint32_t CCALL AVIStreamReadFormat_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL AVIStreamRelease_c(uint32_t a0);
uint32_t CCALL BeginPaint_c(uint32_t a0, uint32_t a1);
uint32_t CCALL ClientToScreen_c(uint32_t a0, uint32_t a1);
uint32_t CCALL CompareStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL CompareStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL CreateEventA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL CreateProcessA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9);
uint32_t CCALL DirectDrawEnumerateA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL DirectInputCreateA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL DirectPlayCreate_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL DirectPlayEnumerateA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL DirectPlayLobbyCreateA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL EndPaint_c(uint32_t a0, uint32_t a1);
uint32_t CCALL FillRect_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL FindWindowA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL FlushFileBuffers_c(uint32_t a0);
uint32_t CCALL FormatMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
uint32_t CCALL FreeConsole_c(void);
uint32_t CCALL FreeEnvironmentStringsA_c(uint32_t a0);
uint32_t CCALL FreeEnvironmentStringsW_c(uint32_t a0);
uint32_t CCALL GetACP_c(void);
uint32_t CCALL GetClientRect_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GetCommandLineA_c(void);
uint32_t CCALL GetCPInfo_c(uint32_t a0, uint32_t a1);

uint32_t CCALL GetDC_c(uint32_t a0);
uint32_t CCALL GetDriveTypeA_c(uint32_t a0);
uint32_t CCALL GetEnvironmentStrings_c(void);
uint32_t CCALL GetEnvironmentStringsW_c(void);
uint32_t CCALL GetExitCodeProcess_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GetFileAttributesA_c(uint32_t a0);
uint32_t CCALL GetFileInformationByHandle_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GetFileType_c(uint32_t a0);
uint32_t CCALL GetLocaleInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL GetLocaleInfoW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL GetLocalTime_c(uint32_t a0);
uint32_t CCALL GetLogicalDriveStringsA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GetMenu_c(uint32_t a0);
uint32_t CCALL GetModuleFileNameA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL GetModuleHandleA_c(uint32_t a0);
uint32_t CCALL GetOEMCP_c(void);
uint32_t CCALL GetProcAddress_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GetStartupInfoA_c(uint32_t a0);
uint32_t CCALL GetStdHandle_c(uint32_t a0);
uint32_t CCALL GetStringTypeA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL GetStringTypeW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL GetSystemPaletteEntries_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL GetSystemTime_c(uint32_t a0);
uint32_t CCALL GetTimeZoneInformation_c(uint32_t a0);
uint32_t CCALL GetUserDefaultLCID_c(void);
uint32_t CCALL GetVersion_c(void);
uint32_t CCALL GetVolumeInformationA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
uint32_t CCALL GetWindowLongA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GetWindowRect_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GlobalAlloc_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GlobalFree_c(uint32_t a0);
uint32_t CCALL GlobalMemoryStatus_c(uint32_t a0);
uint32_t CCALL GlobalSize_c(uint32_t a0);
uint32_t CCALL HeapAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL HeapCreate_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL HeapDestroy_c(uint32_t a0);
uint32_t CCALL HeapFree_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL HeapReAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL HeapSize_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL ICClose_c(uint32_t a0);
uint32_t CCALL ICDecompress_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL ICLocate_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL ICSendMessage_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL IsBadCodePtr_c(uint32_t a0);
uint32_t CCALL IsBadReadPtr_c(uint32_t a0, uint32_t a1);
uint32_t CCALL IsBadWritePtr_c(uint32_t a0, uint32_t a1);
uint32_t CCALL IsValidCodePage_c(uint32_t a0);
uint32_t CCALL IsValidLocale_c(uint32_t a0, uint32_t a1);
uint32_t CCALL joyGetDevCapsA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL joyGetNumDevs_c(void);
uint32_t CCALL joyGetPosEx_c(uint32_t a0, uint32_t a1);
uint32_t CCALL KillTimer_c(uint32_t a0, uint32_t a1);
uint32_t CCALL LCMapStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL LCMapStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL LoadLibraryA_c(uint32_t a0);
uint32_t CCALL LocalFree_c(uint32_t a0);
uint32_t CCALL lstrcpyA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL lstrlenA_c(uint32_t a0);
uint32_t CCALL MapViewOfFile_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL mciGetErrorStringA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL mciSendCommandA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL midiOutPrepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL midiOutReset_c(uint32_t a0);
uint32_t CCALL midiOutShortMsg_c(uint32_t a0, uint32_t a1);
uint32_t CCALL midiOutUnprepareHeader_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL midiStreamClose_c(uint32_t a0);
uint32_t CCALL midiStreamOpen_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL midiStreamOut_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL midiStreamPause_c(uint32_t a0);
uint32_t CCALL midiStreamPosition_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL midiStreamProperty_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL midiStreamRestart_c(uint32_t a0);
uint32_t CCALL midiStreamStop_c(uint32_t a0);
uint32_t CCALL MoveFileA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL MultiByteToWideChar_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL OpenFileMappingA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL OutputDebugStringA_c(uint32_t a0);
uint32_t CCALL PeekNamedPipe_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL RaiseException_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL RegCloseKey_c(uint32_t a0);
uint32_t CCALL RegOpenKeyExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL RegQueryValueExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL ReleaseDC_c(uint32_t a0, uint32_t a1);
uint32_t CCALL ReplyMessage_c(uint32_t a0);
uint32_t CCALL ResetEvent_c(uint32_t a0);
uint32_t CCALL RtlUnwind_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL SendMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL SetConsoleCtrlHandler_c(uint32_t a0, uint32_t a1);
uint32_t CCALL SetConsoleTitleA_c(uint32_t a0);

uint32_t CCALL SetEndOfFile_c(uint32_t a0);
uint32_t CCALL SetEnvironmentVariableA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL SetEvent_c(uint32_t a0);
uint32_t CCALL SetForegroundWindow_c(uint32_t a0);
uint32_t CCALL SetHandleCount_c(uint32_t a0);
uint32_t CCALL SetRect_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL SetStdHandle_c(uint32_t a0, uint32_t a1);
uint32_t CCALL SetTimer_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL SetUnhandledExceptionFilter_c(uint32_t a0);
uint32_t CCALL SetWindowLongA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL SetWindowPos_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);
uint32_t CCALL SetWindowTextA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL SystemParametersInfoA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL TerminateProcess_c(uint32_t a0, uint32_t a1);
uint32_t CCALL UnhandledExceptionFilter_c(uint32_t a0);
uint32_t CCALL UnmapViewOfFile_c(uint32_t a0);
uint32_t CCALL VirtualAlloc_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL VirtualFree_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL WaitForInputIdle_c(uint32_t a0, uint32_t a1);
uint32_t CCALL WaitForSingleObject_c(uint32_t a0, uint32_t a1);
uint32_t CCALL WideCharToMultiByte_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);
uint32_t CCALL WinExec_c(uint32_t a0, uint32_t a1);
uint32_t CCALL WriteConsoleA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL ws2_32_bind_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL ws2_32_closesocket_c(uint32_t a0);
uint32_t CCALL ws2_32_gethostbyname_c(uint32_t a0);
uint32_t CCALL ws2_32_gethostname_c(uint32_t a0, uint32_t a1);
uint32_t CCALL ws2_32_getsockname_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL ws2_32_htonl_c(uint32_t a0);
uint32_t CCALL ws2_32_htons_c(uint32_t a0);
uint32_t CCALL ws2_32_inet_addr_c(uint32_t a0);
uint32_t CCALL ws2_32_inet_ntoa_c(uint32_t a0);
uint32_t CCALL ws2_32_sendto_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL ws2_32_socket_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL ws2_32_WSACleanup_c(void);
uint32_t CCALL ws2_32_WSAStartup_c(uint32_t a0, uint32_t a1);

/* winmm.dll timer functions */
uint32_t CCALL timeBeginPeriod_c(uint32_t uPeriod);
uint32_t CCALL timeEndPeriod_c(uint32_t uPeriod);
uint32_t CCALL timeGetDevCaps_c(uint32_t a0, uint32_t a1);

#ifdef __cplusplus
}
#endif

#endif

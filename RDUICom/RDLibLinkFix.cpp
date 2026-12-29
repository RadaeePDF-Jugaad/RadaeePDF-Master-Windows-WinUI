/*
 * TEMPORARY link fix for lib/win32/RDUI.lib and RDUId.lib (x86 only).
 *
 * RDSVG.obj (plutovg_mmap) calls CreateFileA, GetFileSize and CreateFileMappingA without their
 * declarations: they were compiled as implicit __cdecl functions, so on x86 the objects ask for
 * _CreateFileA, _GetFileSize and _CreateFileMappingA, while kernel32.lib exports the __stdcall
 * names (_CreateFileA@28, ...). The link of RDUICom fails as soon as EPUB support is linked in
 * (EPUBDoc -> UIEPUB -> RDHTMLWrap -> RDHTMLLayout -> RDSVG).
 * x64 and ARM64 have a single calling convention and no name decoration: they link as is.
 *
 * Each forwarder below is __cdecl, like the calls compiled in RDSVG.obj (the caller cleans the
 * stack), and calls the real __stdcall API. /alternatename binds the undecorated name to the
 * forwarder only while it is unresolved, so the fix stays inert once the library is rebuilt.
 *
 * Remove this file once the native library is rebuilt with <windows.h> included in RDSVG.
 */
#if defined(_M_IX86)
#include <windows.h>

// This project builds in the app API partition (WINAPI_FAMILY_APP), where <windows.h> does not
// declare these desktop functions (the reason RDSVG.obj called them undeclared). They are still
// exported by kernel32.dll and resolved through CoreLibraryDependencies.
#if !WINAPI_FAMILY_PARTITION(WINAPI_PARTITION_DESKTOP)
extern "C" {
__declspec(dllimport) HANDLE WINAPI CreateFileA(LPCSTR, DWORD, DWORD, LPSECURITY_ATTRIBUTES, DWORD, DWORD, HANDLE);
__declspec(dllimport) DWORD WINAPI GetFileSize(HANDLE, LPDWORD);
__declspec(dllimport) HANDLE WINAPI CreateFileMappingA(HANDLE, LPSECURITY_ATTRIBUTES, DWORD, DWORD, DWORD, LPCSTR);
}
#endif

extern "C" HANDLE __cdecl RDLinkFix_CreateFileA(LPCSTR name, DWORD access, DWORD share,
    LPSECURITY_ATTRIBUTES sa, DWORD disposition, DWORD flags, HANDLE templ)
{
    return CreateFileA(name, access, share, sa, disposition, flags, templ);
}

extern "C" DWORD __cdecl RDLinkFix_GetFileSize(HANDLE file, LPDWORD size_high)
{
    return GetFileSize(file, size_high);
}

extern "C" HANDLE __cdecl RDLinkFix_CreateFileMappingA(HANDLE file, LPSECURITY_ATTRIBUTES sa,
    DWORD protect, DWORD size_high, DWORD size_low, LPCSTR name)
{
    return CreateFileMappingA(file, sa, protect, size_high, size_low, name);
}

#pragma comment(linker, "/alternatename:_CreateFileA=_RDLinkFix_CreateFileA")
#pragma comment(linker, "/alternatename:_GetFileSize=_RDLinkFix_GetFileSize")
#pragma comment(linker, "/alternatename:_CreateFileMappingA=_RDLinkFix_CreateFileMappingA")
#endif

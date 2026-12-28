typedef unsigned char U8;
typedef unsigned short WCHAR;
typedef int LONG;
typedef U DWORD,HCRYPTPROV,HCRYPTHASH;
typedef void *HANDLE;
#define NULL ((void*)0)
#define MAX_PATH 260
#define GENERIC_READ 0x80000000u
#define FILE_SHARE_READ 1
#define FILE_SHARE_DELETE 4
#define OPEN_EXISTING 3
#define FILE_FLAG_SEQUENTIAL_SCAN 0x08000000
#define INVALID_HANDLE_VALUE ((void*)-1)
#define PROV_RSA_AES 24
#define CRYPT_VERIFYCONTEXT 0xf0000000u
#define CALG_SHA_256 0x800c
#define HP_HASHVAL 2
#define W __attribute__((stdcall))
#define K(t,n,args) extern t W n args
K(HANDLE,CreateFileW,(const WCHAR*,U,U,void*,U,U,HANDLE));
K(U,GetFileSize,(HANDLE,U*));
K(int,ReadFile,(HANDLE,void*,U,U*,void*));
K(int,WriteFile,(HANDLE,const void*,U,U*,void*));
K(int,CloseHandle,(HANDLE));
K(int,MoveFileExW,(const WCHAR*,const WCHAR*,U));
K(U,GetLastError,(void));
K(U,GetTickCount,(void));
K(U,GetCurrentProcessId,(void));
K(U,GetModuleFileNameW,(HANDLE,WCHAR*,U));
K(HANDLE,GetModuleHandleW,(const WCHAR*));
K(void*,GetProcAddress,(HANDLE,const char*));
K(int,VirtualProtect,(void*,U,U,U*));
K(int,FlushInstructionCache,(HANDLE,void*,U));
K(int,CryptAcquireContextW,(U*,void*,void*,U,U));
K(int,CryptCreateHash,(U,U,U,U,U*));
K(int,CryptHashData,(U,const void*,U,U));
K(int,CryptGetHashParam,(U,U,void*,U*,U));
K(int,CryptDestroyHash,(U));
K(int,CryptReleaseContext,(U,U));
K(short,GetAsyncKeyState,(int));
K(HANDLE,GetForegroundWindow,(void));
K(U,GetWindowThreadProcessId,(HANDLE,U*));
K(int,GetClientRect,(HANDLE,int*));
K(int,ReadProcessMemory,(HANDLE,const void*,void*,U,U*));

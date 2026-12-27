// TCG Game Store Simulator. Windows x64, no external runtime libraries.
typedef unsigned int DWORD;
typedef unsigned short W;
typedef void *HANDLE;
extern int SHGetFolderPathW(HANDLE,int,HANDLE,DWORD,W*);
extern int UrlCreateFromPathW(const W*,W*,DWORD*,DWORD);
extern int CreateDirectoryW(const W*,void*);
extern DWORD GetLastError(void);
extern DWORD GetFileAttributesW(const W*);
extern HANDLE CreateFileW(const W*,DWORD,DWORD,void*,DWORD,DWORD,HANDLE);
extern int WriteFile(HANDLE,const void*,DWORD,DWORD*,void*);
extern int CloseHandle(HANDLE);
extern int MoveFileExW(const W*,const W*,DWORD);
extern int DeleteFileW(const W*);
extern long long ShellExecuteW(HANDLE,const W*,const W*,const W*,const W*,int);
extern int MessageBoxW(HANDLE,const W*,const W*,DWORD);
extern void ExitProcess(DWORD) __attribute__((noreturn));
extern const char game_start[],game_end[];
static W folder[260],path[260],temp[260],browser[260],url[4096],args[4120];
static int join(W *out,unsigned cap,const W *a,const W *b){
    unsigned i=0;
    while(*a && i+1<cap)out[i++]=*a++;
    if(*a)return 0;
    while(*b && i+1<cap)out[i++]=*b++;
    out[i]=0;
    return !*b;
}
static int try_edge(int location){
    DWORD size=4096;
    if(SHGetFolderPathW(0,location,0,0,folder)!=0 ||
       !join(browser,260,folder,L"\\Microsoft\\Edge\\Application\\msedge.exe") ||
       GetFileAttributesW(browser)==0xffffffffu) return 0;
    if(UrlCreateFromPathW(path,url,&size,0)<0 ||
       !join(args,4120,L"--app=\"",url) ||
       !join(args,4120,args,L"\""))return 0;
    return ShellExecuteW(0,L"open",browser,args,0,1)>32;
}
static int launch(void){
    // A version-independent file URL preserves browser storage across updates.
    if(SHGetFolderPathW(0,0x1c,0,0,folder)!=0 ||
       !join(folder,260,folder,L"\\TCG Game Store Simulator") ||
       !join(path,260,folder,L"\\game.html") ||
       !join(temp,260,folder,L"\\game.tmp"))return 1;
    if(!CreateDirectoryW(folder,0) && GetLastError()!=183)return 1;
    HANDLE f=CreateFileW(temp,0x40000000,0,0,2,0x80,0);
    if(f==(HANDLE)-1)return 1;
    DWORD size=(DWORD)((unsigned long long)game_end-(unsigned long long)game_start),written=0;
    int ok=WriteFile(f,game_start,size,&written,0);
    if(!CloseHandle(f)||!ok||written!=size||!MoveFileExW(temp,path,1)){
        DeleteFileW(temp);
        return 1;
    }
    // Program Files (x86), Program Files, current user's Local AppData.
    if(try_edge(0x2a)||try_edge(0x26)||try_edge(0x1c))return 0;
    return ShellExecuteW(0,L"open",path,0,folder,1)>32?0:2;
}
#ifndef TEST
void start(void){
    int status=launch();
    if(status)MessageBoxW(0,status==1 ?
      L"Could not install the game file in Local AppData. Check available space and write permissions." :
      L"Could not open the game. Please install Microsoft Edge or choose a default browser for HTML files.",
      L"TCG Game Store Simulator",0x10);
    ExitProcess(status);
}
#endif

// Launcher unit tests using mock Windows APIs on Linux.
#define TEST
#include "launcher.c"
#include <assert.h>
#include <string.h>
static int mode=0, moved=0, opened=0, deleted=0;
static int same(const W*a,const W*b){while(*a && *a==*b){a++;b++;}return *a==*b;}
#define TARGET L"C:\\Users\\Player One\\AppData\\Local\\TCG Game Store Simulator\\game.html"
int SHGetFolderPathW(HANDLE h,int id,HANDLE t,DWORD f,W*p){
    return !join(p,260,id==28?L"C:\\Users\\Player One\\AppData\\Local":L"C:\\Program Files (x86)",L"");
}
int CreateDirectoryW(const W*p,void*a){return 0;}
DWORD GetLastError(void){return 183;}
DWORD GetFileAttributesW(const W*p){return mode==1?0xffffffffu:0;}
HANDLE CreateFileW(const W*p,DWORD a,DWORD b,void*c,DWORD d,DWORD e,HANDLE f){
    assert(same(p,L"C:\\Users\\Player One\\AppData\\Local\\TCG Game Store Simulator\\game.tmp"));
    return (HANDLE)1;
}
int WriteFile(HANDLE f,const void*p,DWORD n,DWORD*w,void*z){
    assert(n>12000000 && !memcmp(p,game_start,n));*w=n-(mode==2);return 1;
}
int CloseHandle(HANDLE f){return 1;}
int MoveFileExW(const W*p,const W*q,DWORD flags){assert(same(q,TARGET)&&flags==1);moved++;return 1;}
int DeleteFileW(const W*p){deleted++;return 1;}
int UrlCreateFromPathW(const W*p,W*q,DWORD*n,DWORD flags){
    assert(same(p,TARGET));return !join(q,*n,L"file:///C:/Test%20Game/game.html",L"");
}
long long ShellExecuteW(HANDLE h,const W*v,const W*app,const W*param,const W*dir,int show){
    assert(moved && same(v,L"open"));
    if(param){
        assert(same(param,L"--app=\"file:///C:/Test%20Game/game.html\""));
        if(mode==3)return 2;
    }else assert(same(app,TARGET));
    opened++;return 42;
}
int main(void){
    for(mode=0;mode<4;mode++){
        moved=opened=deleted=0;
        int status=launch();
        if(mode==2)assert(status==1 && !moved && !opened && deleted);
        else assert(!status && moved==1 && opened==1 && !deleted);
    }
}

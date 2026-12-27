#!/bin/bash
set -eu
cd "$(dirname "$0")"
out=TCG-Game-Store-Simulator-v0.12.79-win64.exe
mkdir -p obj
imports(){
  lib=$1
  shift
  printf 'LIBRARY %s.dll\nEXPORTS\n' "$lib" >obj/$lib.def
  printf '%s\n' "$@" >>obj/$lib.def
  printf '.text\n' >obj/$lib.s
  for symbol in "$@"; do printf '.global %s\n%s: ret\n' "$symbol" "$symbol" >>obj/$lib.s; done
  as --64 -o obj/$lib.o obj/$lib.s
  ld -mi386pep --shared -e 0 --out-implib obj/$lib.a -o obj/$lib.dll obj/$lib.o obj/$lib.def
  rm obj/$lib.dll
}
imports KERNEL32 CreateDirectoryW GetLastError GetFileAttributesW CreateFileW WriteFile CloseHandle MoveFileExW DeleteFileW ExitProcess
imports SHELL32 SHGetFolderPathW ShellExecuteW
imports USER32 MessageBoxW
imports SHLWAPI UrlCreateFromPathW
gcc -Os -Wall -Wextra -ffreestanding -fno-ident -fshort-wchar -mno-red-zone -mabi=ms -fpie -fno-stack-protector -fno-asynchronous-unwind-tables -c launcher.c -o obj/launcher.o
as --64 -o obj/game.o game.S
ld -mi386pep --subsystem windows --no-insert-timestamp -s -e start -o "$out" obj/launcher.o obj/game.o obj/*.a

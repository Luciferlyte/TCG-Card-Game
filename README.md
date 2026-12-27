# TCG Game Store Simulator

Open packs, build your collection, stock the shelves and grow your own card shop.

## Play on Windows

Download the **win64.exe** file under Releases. Open it to play offline. This is an unsigned x64 Windows launcher for the HTML game. No separate game download, installer or administrator access is needed. It uses Microsoft Edge in an app window when available and otherwise requests the default HTML browser.

The launcher writes the bundled game to `%LOCALAPPDATA%\TCG Game Store Simulator\game.html` each time. It exits after requesting the window. The game can also be opened directly from index.html without the launcher.

## Saves

Saves live in the browser profile. Use the same browser and profile to continue playing. Before switching computers, moving from another copy, or clearing browsing data, export your save from Settings and keep the password. Import it from Settings in the new copy. No personal save is included in the download.

## Build from source

From this directory on Linux x86-64 with Bash, GCC and GNU binutils with i386pep support (tested with binutils 2.44), run:

```sh
bash build.sh
```

The script creates import libraries for Windows system functions, then compiles the launcher and embeds game.html. Only the resulting EXE is needed to play. Run the mock API unit tests on Linux with:

```sh
gcc -fshort-wchar test.c game.S -o test && ./test
```

Before publishing a Windows build, check launch, new game, saving, closing and continuing on Windows. Check the in-game save export and import controls as well.

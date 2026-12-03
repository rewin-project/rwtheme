# rwtheme

rwtheme is an utility that allows user to customize windows' non-client area (such as titlebar, minimize/maximize/close buttons and borders) using its own rendering engine.

## Building

### Windows

Requirements: MinGW-w64 (I recommend portable [w64devkit](https://github.com/skeeto/w64devkit)) and [Git](https://git-scm.com/install/windows).

```
git clone https://github.com/rewin-project/rwtheme
cd rwtheme
make -C rwthememgr
```

### Linux (cross-compilation)

Requirements: MinGW-w64 and Git.

```
git clone https://github.com/rewin-project/rwtheme
cd rwtheme
make -C rwthememgr CC=x86_64-w64-mingw32-gcc
```

## Usage

1. Windows Defender can mark rwtheme as malware because it injects a DLL into every single process that created a window, so consider adding it to exclusion list or disable Defender at all (for example, using [windows-defender-remover](https://github.com/ionuttbara/windows-defender-remover));
2. rwtheme works better without DWM, but DWM is required to run Explorer, and Explorer is required to run UWP apps. If you don't need Explorer and UWP, you can [disable DWM](docs/dwm.md);
3. 

# Binary Resources — Embedding Files into a Windows Executable

A C project demonstrating how to embed binary files (PNG images, WAV audio) directly into a Windows `.exe` using the Windows Resource API, then load and use them at runtime without any external files.

## What It Does

When the program runs:
1. Loads an embedded PNG image from the executable's resource section
2. Decodes it in memory using `stb_image`
3. Displays it in an SDL2 window
4. Plays an embedded WAV sound using the Windows `PlaySound` API
5. Keeps the window open until the user closes it

No external files needed — the image and sound are baked into the `.exe`.

## How It Works

### 1. Defining Resources (`resource.h`)
```c
#define IDR_PNG1  101   // ID for the embedded PNG
#define IDR_BEEP1 201   // ID for the embedded WAV
```

### 2. Embedding into the Executable (`resource.rc`)
```rc
IDR_PNG1  RCDATA "logo.png"
IDR_BEEP1 WAVE   "beep.wav"
```
The RC compiler compiles these files into the `.res` format, which the linker then embeds into the `.exe`'s resource section.

### 3. Accessing at Runtime (`main.c`)
```c
// 1. Find the resource in the executable
HRSRC hRes = FindResource(NULL, MAKEINTRESOURCE(IDR_PNG1), RT_RCDATA);

// 2. Load and lock it to get a raw pointer
HGLOBAL hMem  = LoadResource(NULL, hRes);
DWORD   size  = SizeofResource(NULL, hRes);
void*   data  = LockResource(hMem);

// 3. Decode PNG directly from memory (no file I/O)
unsigned char* pixels = stbi_load_from_memory(data, size, &w, &h, &ch, 4);
```

## Project Structure

```
BinaryResources/
├── EmbeddedPNG/
│   ├── EmbeddedPNG.sln              # Visual Studio solution
│   └── EmbeddedPNG/
│       ├── main.c                   # Main program
│       ├── resource.h               # Resource ID definitions
│       ├── resource.rc              # Resource script (embeds logo.png + beep.wav)
│       ├── stb_image.h              # Single-header PNG decoder (stb library)
│       ├── logo.png                 # Image to embed
│       └── beep.wav                 # Sound to embed
├── Embedded_Resource_Techniques_Documentation.pdf
└── binaryresources.pptx
```

## Requirements

- Windows (Win32 API)
- Visual Studio 2019 or later (MSVC compiler)
- SDL2 — place `SDL2.dll` next to the built `.exe`

## Building

1. Open `EmbeddedPNG/EmbeddedPNG.sln` in Visual Studio
2. Select **x64 > Debug** or **x64 > Release**
3. Build → **Ctrl+Shift+B**
4. Copy `SDL2.dll` into the output folder (`x64/Debug/` or `x64/Release/`)
5. Run `EmbeddedPNG.exe`

## Dependencies

| Library | Purpose | How included |
|---|---|---|
| [SDL2](https://www.libsdl.org/) | Window creation and rendering | Linked via project settings |
| [stb_image](https://github.com/nothings/stb) | PNG decoding from memory | Single header file (`stb_image.h`) |
| `winmm.lib` | `PlaySound` API for WAV playback | `#pragma comment(lib, "winmm.lib")` |

## Key Concepts

**Why embed resources?**
- Single-file distribution — no external assets to manage or lose
- Assets cannot be easily extracted or replaced by end users
- Guaranteed availability at runtime (no missing file errors)

**Win32 Resource API flow:**
```
logo.png  ──► RC compiler ──► .res ──► Linker ──► .exe (resource section)
                                                        │
                                               FindResource()
                                               LoadResource()
                                               LockResource()  ──► raw bytes in memory
```

**Replacing the embedded files:**
Swap `logo.png` or `beep.wav` with any other PNG/WAV file, rebuild, and the new files will be embedded automatically.

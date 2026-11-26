# mem

CLI tool for AI-driven dynamic analysis of Windows applications.

## Overview

`mem` is a native binary, so there is no runtime, interpreter or
VM to start up and every operation runs at native speed. This
makes it very fast to invoke, even when an AI agent calls it
many times in a row.

It talks to target processes directly through the Windows API
with no extra layers in between.

### Modularity

It was designed with modularity in mind. Every option
(`-r`, `-w`, `-b`, `-p`, `-h`) is a small, self-contained class
derived from `Parameter`. Options are created by a factory.

To add another option you:
 - create a <option-name>.h + <option-name>.cpp
 - write the class definition(see [Read.h](Read.h) for reference)
 - write the handler function(see [Read.cpp](Read.cpp) for reference)
 - wire it up in [ParameterFactory.cpp](ParameterFactory.cpp)

Arguments to options are passed as an array of string pointers
straight from argv, so you will need to parse them
(see [Parameter.cpp:5](Parameter.cpp:5) for reference).

## Build

Build using Visual Studio.

## Usage

Run as Administrator. 

Help:
```
mem -h
```
## Features
 - Get the virtual memory base address of a module of a process.
 - Read memory at a virtual address of a process
 - Write memory at a virtual address of a process(writing to non-writable memory is supported)
 - Byte pattern scan of a module of a process.
 
## Speed
Compared to a mirrored program written in Python(3.14.10), using 'ctypes' for Win32 calls,
mem is at least 2.5x faster on average.

| Scenario | What it does | mem.exe (ms) | mem.py (ms) | Speedup |
|---|---|---:|---:|---:|
| `help` | -h (program start-up cost) | 16.5 | 40.4 | 2.5x |
| `base` | -b: module base address lookup | 15.4 | 51.9 | 3.4x |
| `read-16` | -r: read 16 bytes | 15.9 | 52.8 | 3.3x |
| `read-4k` | -r: read 4096 bytes (printed) | 19.4 | 53.6 | 2.8x |
| `read-64k` | -r: read 65536 bytes (saved to a .bin file) | 19.7 | 52.8 | 2.7x |
| `write` | -w: write 4 bytes to writable memory | 15.6 | 51.2 | 3.3x |
| `write-ro` | -w: write 4 bytes to read-only memory (VirtualProtectEx path) | 16.1 | 52.4 | 3.3x |
| `scan-hit` | -p: pattern found immediately (MZ header) | 16.1 | 53.9 | 3.3x |
| `scan-miss` | -p: pattern absent, scans the whole module | 24.8 | 327.0 | 13.2x |
| `chain` | -r -w -r chained in one command | 16.8 | 55.6 | 3.3x |

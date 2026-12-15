"""Name a module offset (function and source line) from the module's PDB, with dbghelp.

    python -I pdb_symbol.py IMAGE OFFSET [OFFSET ...]
"""
import ctypes
import os
import sys
from ctypes import wintypes

dbghelp = ctypes.WinDLL("dbghelp")
kernel32 = ctypes.WinDLL("kernel32")


class SYMBOL_INFO(ctypes.Structure):
    _fields_ = [("SizeOfStruct", wintypes.ULONG), ("TypeIndex", wintypes.ULONG), ("Reserved", ctypes.c_uint64 * 2),
                ("Index", wintypes.ULONG), ("Size", wintypes.ULONG), ("ModBase", ctypes.c_uint64),
                ("Flags", wintypes.ULONG), ("Value", ctypes.c_uint64), ("Address", ctypes.c_uint64),
                ("Register", wintypes.ULONG), ("Scope", wintypes.ULONG), ("Tag", wintypes.ULONG),
                ("NameLen", wintypes.ULONG), ("MaxNameLen", wintypes.ULONG), ("Name", ctypes.c_char * 512)]


class IMAGEHLP_LINE64(ctypes.Structure):
    _fields_ = [("SizeOfStruct", wintypes.DWORD), ("Key", ctypes.c_void_p), ("LineNumber", wintypes.DWORD),
                ("FileName", ctypes.c_char_p), ("Address", ctypes.c_uint64)]


dbghelp.SymLoadModuleEx.restype = ctypes.c_uint64
dbghelp.SymLoadModuleEx.argtypes = [wintypes.HANDLE, wintypes.HANDLE, ctypes.c_char_p, ctypes.c_char_p,
                                    ctypes.c_uint64, wintypes.DWORD, ctypes.c_void_p, wintypes.DWORD]
dbghelp.SymFromAddr.argtypes = [wintypes.HANDLE, ctypes.c_uint64, ctypes.POINTER(ctypes.c_uint64),
                                ctypes.POINTER(SYMBOL_INFO)]
dbghelp.SymGetLineFromAddr64.argtypes = [wintypes.HANDLE, ctypes.c_uint64, ctypes.POINTER(wintypes.DWORD),
                                         ctypes.POINTER(IMAGEHLP_LINE64)]
dbghelp.SymInitialize.argtypes = [wintypes.HANDLE, ctypes.c_char_p, wintypes.BOOL]

process = wintypes.HANDLE(0x1234)
image = os.path.abspath(sys.argv[1])
dbghelp.SymSetOptions(0x2 | 0x10)  # UNDNAME | LOAD_LINES
assert dbghelp.SymInitialize(process, os.path.dirname(image).encode(), False)
base = dbghelp.SymLoadModuleEx(process, None, image.encode(), None, 0x10000000, os.path.getsize(image), None, 0)
assert base, ctypes.get_last_error()
for text in sys.argv[2:]:
    address = base + int(text, 16)
    info = SYMBOL_INFO()
    info.SizeOfStruct = ctypes.sizeof(SYMBOL_INFO) - 512 + 1
    info.MaxNameLen = 511
    disp = ctypes.c_uint64()
    name = "?"
    if dbghelp.SymFromAddr(process, address, ctypes.byref(disp), ctypes.byref(info)):
        name = f"{info.Name.decode()}+0x{disp.value:x}"
    line = IMAGEHLP_LINE64()
    line.SizeOfStruct = ctypes.sizeof(IMAGEHLP_LINE64)
    ldisp = wintypes.DWORD()
    where = ""
    if dbghelp.SymGetLineFromAddr64(process, address, ctypes.byref(ldisp), ctypes.byref(line)):
        where = f" {line.FileName.decode()}:{line.LineNumber}"
    print(f"{text}: {name}{where}")

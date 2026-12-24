#pragma once

// The C++ runtime hooks the engine's static initialisers use: __cxa_atexit (fn_7100000250 in main, a library
// function), to which they pass a static object's destructor, and the module's DSO handle (__dso_handle;
// gen_lift lifts it without a name) that every such call passes. In this build the handler table has no room
// (its start and end are one address, 0x7101d46060), so every call returns -1 and registers nothing. The
// handle is hidden, so it is reached directly, not through the GOT.
//
// Names, layouts and comments in this file: (checked #1411)

extern "C" int __cxa_atexit(void (*dtor)(void*), void* obj, void* dso);
int fn_7100000250(void (*dtor)(void*), void* obj, void* dso);  // __cxa_atexit, as main names it
extern char g_unk_7101a19000[] __attribute__((visibility("hidden")));  // the module's DSO handle

#pragma once

// The pool global that UnkBufferString<0x20, ...> (src/game_aca57c/UnkBufferString.h) takes as its
// template argument; outside every unit's data span, so it has a header of its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
extern void* g_unk_7101a1b5a0[];
extern void* g_inline_string_64_allocator_vtable[];
extern void* g_unk_7101a1b750[];
extern char* g_unk_71726b2398;

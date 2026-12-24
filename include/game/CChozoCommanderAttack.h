// Inferred names, layouts and comments are unchecked unless marked.
#pragma once

#include "game/CAttack.h"
#include "reflected/CChozoCommanderAttack.h"

// CChozoCommanderAttack's vtable: its subclasses' constructors store it between CAttack's and their own.
extern void* g_unk_7101a35248[];
// A vtable the zero laser attack's copy and the AI component's destructor both store (placeholder name).
extern void* g_unk_7101a364e8[];

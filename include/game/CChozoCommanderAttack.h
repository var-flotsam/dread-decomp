#pragma once

#include "game/CAttack.h"

// CChozoCommanderAttack's vtable: its subclasses' constructors store it between CAttack's and their own.
extern void* g_unk_7101a35248[];
// A vtable the zero laser attack's copy and the AI component's destructor both store (placeholder name).
extern void* g_unk_7101a364e8[];

struct CChozoCommanderAttack : CAttack {
    ~CChozoCommanderAttack() override;
    u64 field_0x28;
    u64 field_0x30;
    u64 field_0x38;
    u64 field_0x40;
};

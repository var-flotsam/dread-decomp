#pragma once

// The part of an attack that the subclasses' destructors and resets share. UnkAttackBase is
// CAttack's layout (reflected/CAttack.h, size 0x28) seen without its virtual functions: the vtable
// as a raw pointer, the owner (+0x8) and the key of the timeline the attack plays when it ends
// (+0x18). The subclass views derive from it and pad from +0x20 (CAttack itself has a field there),
// so they cannot derive from CAttack directly.
// fn_71003609b8 is defined in src/game/CAttack/fn_71003609b8.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "game/CAttack.h"
#include "game/UnkActor.h"
#include "types.h"

struct UnkAttackBase {
    void** vtable;
    UnkActor* field_0x8;
    u8 pad_0x10[0x8];
    u8 field_0x18[0x8];
};

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(__builtin_offsetof(UnkAttackBase, field_0x8) == __builtin_offsetof(CAttack, owner),
              "UnkAttackBase.field_0x8 is CAttack.owner");
static_assert(__builtin_offsetof(UnkAttackBase, pad_0x10) == __builtin_offsetof(CAttack, elapsed_time) &&
                  __builtin_offsetof(CAttack, waiting_for_track) < __builtin_offsetof(UnkAttackBase, field_0x18),
              "UnkAttackBase.pad_0x10 holds CAttack.elapsed_time and CAttack.waiting_for_track");
static_assert(__builtin_offsetof(UnkAttackBase, field_0x18) == __builtin_offsetof(CAttack, end_timeline_hash),
              "UnkAttackBase.field_0x18 is CAttack.end_timeline_hash");
static_assert(sizeof(UnkAttackBase) == __builtin_offsetof(CAttack, char_class),
              "UnkAttackBase ends where CAttack's last field begins");
#pragma clang diagnostic pop

// The part of the subclasses' destructors and resets that hands the attack's actor to the
// manager (g_unk_71726af468) when its AI component asks for it, then updates two other actor
// components.
void fn_71003609b8(UnkAttackBase* self);
void fn_71003608ac(UnkAttackBase* self);

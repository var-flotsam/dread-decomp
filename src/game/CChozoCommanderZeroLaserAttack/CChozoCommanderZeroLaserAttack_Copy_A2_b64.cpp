// CChozoCommanderZeroLaserAttack's unit: two identical copy constructors of a layered class (the three
// bases of src/game/CChozoCommanderAirAttack/fn_7100424c08.cpp, then the last layer: two words, a word,
// an array of 8-byte elements copied with its settings and reserved to the other's capacity, and four
// words).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "reflected/CChozoCommanderZeroLaserAttack.h"
#include "types.h"

static inline void CopyZeroLaser(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderZeroLaserAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderZeroLaserAttack*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    __builtin_memcpy(&attack->owner, &source->owner, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    __builtin_memcpy(&attack->chozo_commander_air_char_class, &source->chozo_commander_air_char_class, 8);
    *reinterpret_cast<void***>(self) = &g_unk_7101a364e8[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 20);

    auto* v = reinterpret_cast<base::global::CRntVector<u64>*>(self + 0x68);
    auto* o = reinterpret_cast<const base::global::CRntVector<u64>*>(other + 0x68);
    v->data = nullptr;
    v->count = 0;
    v->capacity = 0;
    v->step = o->step;
    v->grow_on_access = o->grow_on_access;
    v->flags = o->flags;
    v->allocator = o->allocator;
    v->Reserve(o->capacity);
    __builtin_memcpy(v->data, o->data, (u64)o->count * sizeof(u64));
    v->count = o->count;

    *reinterpret_cast<u32*>(self + 0x90) = *reinterpret_cast<const u32*>(other + 0x90);
    *reinterpret_cast<u32*>(self + 0x94) = *reinterpret_cast<const u32*>(other + 0x94);
    *reinterpret_cast<u32*>(self + 0x98) = *reinterpret_cast<const u32*>(other + 0x98);
    *reinterpret_cast<u32*>(self + 0x9c) = *reinterpret_cast<const u32*>(other + 0x9c);
}

void fn_71004458bc(char* self, const char* other) { CopyZeroLaser(self, other); }
void fn_7100445a28(char* self, const char* other) { CopyZeroLaser(self, other); }

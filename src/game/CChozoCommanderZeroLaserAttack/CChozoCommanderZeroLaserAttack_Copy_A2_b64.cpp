// CChozoCommanderZeroLaserAttack's unit: two identical copy constructors of a layered class (the three
// bases of src/game/CChozoCommanderAirAttack/fn_7100424c08.cpp, then the last layer: two words, a word,
// an array of 8-byte elements copied with its settings and reserved to the other's capacity, and four
// words).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/CAttack.h"
#include "game/CChozoCommanderAirAttack.h"
#include "game/CChozoCommanderAttack.h"
#include "reflected/CChozoCommanderZeroLaserAttack.h"
#include "types.h"

struct UnkZeroLaser_A2_b64 : CChozoCommanderAirAttack {
    void* field_0x50;
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    base::global::CRntVector<u64> field_0x68;
    u32 field_0x90;
};

static inline void CopyZeroLaser(char* self, const char* other) {
    auto* attack = reinterpret_cast<CChozoCommanderZeroLaserAttack*>(self);
    auto* source = reinterpret_cast<const CChozoCommanderZeroLaserAttack*>(other);
    auto* copy = reinterpret_cast<UnkZeroLaser_A2_b64*>(self);
    auto* original = reinterpret_cast<const UnkZeroLaser_A2_b64*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a35248[2];
    __builtin_memcpy(&attack->aim_angle, &source->aim_angle, 32);
    *reinterpret_cast<void***>(self) = &g_unk_7101a35018[2];
    attack->chozo_commander_air_char_class = source->chozo_commander_air_char_class;
    *reinterpret_cast<void***>(self) = &g_unk_7101a364e8[2];
    __builtin_memcpy(self + 0x50, other + 0x50, 20);

    new (&copy->field_0x68) base::global::CRntVector<u64>(original->field_0x68);

    copy->field_0x90 = original->field_0x90;
    attack->field_0x94 = source->field_0x94;
}

void fn_71004458bc(char* self, const char* other) { CopyZeroLaser(self, other); }
void fn_7100445a28(char* self, const char* other) { CopyZeroLaser(self, other); }

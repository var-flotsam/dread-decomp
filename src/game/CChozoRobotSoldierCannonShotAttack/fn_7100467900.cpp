// Copy constructor of a layered class with a refcounted pointer at +0x60.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAttack.h"
#include "game/CChozoRobotSoldierCannonShotAttack.h"
#include "game/UnkRecord_467b2c.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_7100467900(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    auto* record = reinterpret_cast<UnkRecord_467b2c*>(self);
    auto* source_record = reinterpret_cast<const UnkRecord_467b2c*>(other);
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *attack = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a383a0[2];
    __builtin_memcpy(self + 0x28, other + 0x28, 37);
    record->field_0x50.x = source_record->field_0x50.x;
    record->field_0x50.y = source_record->field_0x50.y;
    record->field_0x50.z = source_record->field_0x50.z;
    *reinterpret_cast<u32*>(self + 0x5c) = *reinterpret_cast<const u32*>(other + 0x5c);
    record->field_0x60.handle = nullptr;
    WeakHandle* n = source_record->field_0x60.handle;
    if (n) {
        ++n->ref_count;
        WeakHandle* old = record->field_0x60.handle;
        if (old) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        record->field_0x60.handle = n;
    }
    *reinterpret_cast<u64*>(self + 0x68) = *reinterpret_cast<const u64*>(other + 0x68);
}

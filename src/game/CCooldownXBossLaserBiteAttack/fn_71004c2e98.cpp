// Copy constructor of a three-level class whose last level also holds a refcounted pointer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkRecord_4c3034.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_71004c2e98(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    auto* record = reinterpret_cast<UnkRecord_4c3034*>(self);
    auto* source_record = reinterpret_cast<const UnkRecord_4c3034*>(other);
    auto* listener = &record->field_0x78;
    auto* source_listener = &source_record->field_0x78;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *attack = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e3a8[2];
    record->def = source_record->def;
    record->field_0x30.center.x = source_record->field_0x30.center.x;
    record->field_0x30.center.y = source_record->field_0x30.center.y;
    record->field_0x30.axis_x.x = source_record->field_0x30.axis_x.x;
    record->field_0x30.axis_x.y = source_record->field_0x30.axis_x.y;
    record->field_0x30.axis_y.x = source_record->field_0x30.axis_y.x;
    record->field_0x30.axis_y.y = source_record->field_0x30.axis_y.y;
    record->field_0x30.size.x = source_record->field_0x30.size.x;
    record->field_0x30.size.y = source_record->field_0x30.size.y;
    record->field_0x30.offset = source_record->field_0x30.offset;
    record->field_0x30.angle = source_record->field_0x30.angle;
    __builtin_memcpy(self + 0x58, other + 0x58, 9);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e4b0[2];
    __builtin_memcpy(self + 0x68, other + 0x68, 13);
    *reinterpret_cast<void***>(listener) = &g_unk_7101a22d48[2];
    listener->context = source_listener->context;
    listener->callback = source_listener->callback;
    listener->component.handle = nullptr;
    WeakHandle* n = source_listener->component.handle;
    if (n) {
        ++n->ref_count;
        WeakHandle* old = listener->component.handle;
        if (old) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        listener->component.handle = n;
    }
}

// Copy constructor of a layered class with a refcounted pointer at +0x88.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/UnkRecord_4ca1a0.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CAttack.h"
#include "types.h"

void fn_71004ca010(char* self, const char* other) {
    auto* attack = reinterpret_cast<CAttack*>(self);
    auto* source = reinterpret_cast<const CAttack*>(other);
    auto* copy = reinterpret_cast<UnkRecord_4ca1a0*>(self);
    auto* original = reinterpret_cast<const UnkRecord_4ca1a0*>(other);
    auto* listener = &copy->field_0x70;
    auto* source_listener = &original->field_0x70;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    *attack = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e3a8[2];
    copy->def = original->def;
    copy->field_0x30.center.x = original->field_0x30.center.x;
    copy->field_0x30.center.y = original->field_0x30.center.y;
    copy->field_0x30.axis_x.x = original->field_0x30.axis_x.x;
    copy->field_0x30.axis_x.y = original->field_0x30.axis_x.y;
    copy->field_0x30.axis_y.x = original->field_0x30.axis_y.x;
    copy->field_0x30.axis_y.y = original->field_0x30.axis_y.y;
    copy->field_0x30.size.x = original->field_0x30.size.x;
    copy->field_0x30.size.y = original->field_0x30.size.y;
    copy->field_0x30.offset = original->field_0x30.offset;
    copy->field_0x30.angle = original->field_0x30.angle;
    __builtin_memcpy(self + 0x58, other + 0x58, 9);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e8b8[2];
    copy->field_0x68 = original->field_0x68;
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

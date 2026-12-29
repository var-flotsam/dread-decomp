// Copy constructor of a three-level class whose last level also holds a refcounted pointer.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/AnimationListener.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAttack.h"
#include "game/CCooldownXBossAttack.h"
#include "game/CCooldownXBossStrongWhipAttack.h"
#include "game/UnkRecord_4caf24.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

void fn_71004cad88(char* self, const char* other) {
    auto* attack = reinterpret_cast<UnkRecord_4caf24*>(self);
    auto* source = reinterpret_cast<const UnkRecord_4caf24*>(other);
    auto* listener = &attack->field_0x78;
    auto* source_listener = &source->field_0x78;
    *reinterpret_cast<void***>(self) = &g_unk_7101a24060[2];
    static_cast<CAttack&>(*attack) = *source;
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e3a8[2];
    attack->def = source->def;
    attack->field_0x30.center.x = source->field_0x30.center.x;
    attack->field_0x30.center.y = source->field_0x30.center.y;
    attack->field_0x30.axis_x.x = source->field_0x30.axis_x.x;
    attack->field_0x30.axis_x.y = source->field_0x30.axis_x.y;
    attack->field_0x30.axis_y.x = source->field_0x30.axis_y.x;
    attack->field_0x30.axis_y.y = source->field_0x30.axis_y.y;
    attack->field_0x30.size.x = source->field_0x30.size.x;
    attack->field_0x30.size.y = source->field_0x30.size.y;
    attack->field_0x30.offset = source->field_0x30.offset;
    attack->field_0x30.angle = source->field_0x30.angle;
    __builtin_memcpy(self + 0x58, other + 0x58, 9);
    *reinterpret_cast<void***>(self) = &g_unk_7101a3e9c0[2];
    __builtin_memcpy(self + 0x68, other + 0x68, 12);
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

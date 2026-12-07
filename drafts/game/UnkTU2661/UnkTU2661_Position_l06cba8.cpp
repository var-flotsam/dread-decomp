// Unit 2661 (CCutscene::CTunableCutscene): finds the first cutscene entry fn_71010661a0 reports as started
// and gives the position of its actor's node named by fn_7101065a10. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "game/CModelUpdaterComponent.h"
#include "types.h"

using base::global::CStrId;

void fn_71010661a0(char* p0, char* p1, char* p2);
CStrId fn_7101065a10(void* updater);

struct UnkCutsceneActor_l06cba8 {
    u8 pad_0x0[0x228];
    void* field_0x228;  // 0x228
};

struct UnkCutsceneEntry_l06cba8 {
    u8 pad_0x0[0x18];
    UnkCutsceneActor_l06cba8* actor;  // 0x18
    u8 pad_0x20[0x10];

    bool IsStarted() {
        bool started = false;
        bool second = false;
        fn_71010661a0(reinterpret_cast<char*>(this), reinterpret_cast<char*>(&started),
                      reinterpret_cast<char*>(&second));
        return started;
    }
};
static_assert(sizeof(UnkCutsceneEntry_l06cba8) == 0x30, "entry size");

struct UnkCutscene_l06cba8 {
    u8 pad_0x0[0x150];
    UnkCutsceneEntry_l06cba8* entries;  // 0x150
    u32 count;                          // 0x158

    UnkCutsceneEntry_l06cba8* End() { return entries + count; }
    // The first entry fn_71010661a0 reports as started, or End().
    UnkCutsceneEntry_l06cba8* FindStarted() {
        UnkCutsceneEntry_l06cba8* it = entries;
        if (count == 0)
            return End();
        while (!it->IsStarted()) {
            ++it;
            if (it == End())
                return it;
        }
        return it;
    }
};

struct UnkPosition_l06cba8 {
    f32 x;
    f32 y;
    f32 z;
};

bool fn_710106cba8(UnkCutscene_l06cba8* self, UnkPosition_l06cba8* out) {
    UnkCutsceneEntry_l06cba8* it = self->FindStarted();
    if (it == self->End())
        return false;
    UnkCutsceneActor_l06cba8* actor = it->actor;
    if (!actor)
        return false;

    u64 key = fn_7101065a10(actor->field_0x228).data->Key();
    base::math::Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    fn_71011735e8(static_cast<UnkEntity*>(actor->field_0x228), &key, &m, 0);
    out->x = m.m[3];
    out->y = m.m[7];
    out->z = m.m[11];
    return true;
}

// CTriggerComponent unit: switches a trigger's sound state (reverb, low-pass and the environment manager) when
// its active flag changes. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "types.h"

struct UnkSoundHandle_b46a1;

void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);
u32 fn_710010a8a0(u32 v);
char* fn_7100d8e274(char* p0);
char* fn_7100d8e280(char* p0);

struct UnkTriggerSound_la5f3b0 {
    u8 pad_0x0[0x40];
    u32 field_0x40;
    u32 field_0x44;
    bool field_0x48;
    bool field_0x49;
};

// A set of sound groups, built at run time on first use.
struct UnkSoundGroups_la5f3b0 {
    u32 bits;
    UnkSoundGroups_la5f3b0(u32 b) : bits(b) {}
};

static inline void* EnvironmentManager() {
    void* manager = g_unk_7101d47368;
    if (!manager) {
        manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return manager;
}

void fn_7100a5f3b0(UnkTriggerSound_la5f3b0* self, bool active) {
    if (!self->field_0x49 || self->field_0x48 == active)
        return;
    static const UnkSoundGroups_la5f3b0 s_groups(0x61);
    if (active) {
        fn_7100d8e274(static_cast<char*>(EnvironmentManager()));
        alignas(8) u32 reverb = 1;
        fn_7100108b90(reinterpret_cast<char*>(g_unk_7101d4d820), self->field_0x40,
                      *reinterpret_cast<const UnkSoundHandle_b46a1*>(&reverb), 0.2f);
        alignas(8) u32 mask = s_groups.bits;
        fn_7100108c2c(g_unk_7101d4d820, &mask, fn_710010a8a0(self->field_0x44), 0.2f);
    } else {
        alignas(8) u32 mask = s_groups.bits;
        fn_7100108c2c(g_unk_7101d4d820, &mask, 0, 0.2f);
        alignas(8) u32 reverb = 1;
        fn_7100108be8(g_unk_7101d4d820, &reverb, 0.2f);
        fn_7100d8e280(static_cast<char*>(EnvironmentManager()));
    }
    self->field_0x48 = active;
}

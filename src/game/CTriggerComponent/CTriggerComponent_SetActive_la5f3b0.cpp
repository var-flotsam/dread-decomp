// CTriggerComponent unit: switches a trigger's sound state (reverb, low-pass and the environment manager) when
// its active flag changes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection.h"
#include "base/snd/CSoundSystem.h"
#include "game/UnkSoundHandle_b46a1.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "types.h"

void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);
u32 fn_710010a8a0(u32 v);
char* fn_7100d8e274(char* p0);
char* fn_7100d8e280(char* p0);

struct UnkTriggerComponent_ovb0067;

// The sound fields of a CTriggerComponent.
struct UnkTriggerSound_la5f3b0 {
    u8 pad_0x0[0x40];
    u32 field_0x40;
    u32 field_0x44;
    bool field_0x48;
    bool field_0x49;
};

// A constant set of sound groups.
struct UnkSoundGroupBits_la5f3b0 {
    u32 bits;
    UnkSoundGroupBits_la5f3b0(u32 b) : bits(b) {}
};

// A set of sound groups, passed around by value.
struct alignas(8) UnkSoundGroups_la5f3b0 {
    u32 bits;
    UnkSoundGroups_la5f3b0(u32 b) : bits(b) {}
    UnkSoundGroups_la5f3b0(const UnkSoundGroupBits_la5f3b0& groups) : bits(groups.bits) {}
    UnkSoundGroups_la5f3b0(const UnkSoundGroups_la5f3b0& other) : bits(other.bits) {}
};

// Statics of this TU that aren't reconstructed: padding that puts the guard of the trigger's sound groups
// at its original distance from them in the TU's merged globals. The merged block is sorted by size, then
// by first use: the 4-byte groups, seven 8-byte statics (ids that fn_7100a64bb0 sets up), the guard.
namespace {
alignas(8) char unk_statics_0[0x8];
alignas(8) char unk_statics_1[0x8];
alignas(8) char unk_statics_2[0x8];
alignas(8) char unk_statics_3[0x8];
alignas(8) char unk_statics_4[0x8];
alignas(8) char unk_statics_5[0x8];
alignas(8) char unk_statics_6[0x8];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 56 bytes of statics between the sound groups and their guard
void refl_UnkStaticsUse_7100a5f3b0(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = unk_statics_6;
    out[7] = &unk_statics_anchor;
}

inline char* EnvironmentManager_la5f3b0() {
    void* manager = g_unk_7101d47368;
    if (!manager) {
        manager = AllocateObject(0x4c8, 0x3f);
        fn_7100d8ced8(manager);
        g_unk_7101d47368 = manager;
    }
    return static_cast<char*>(manager);
}

inline void SetReverb_la5f3b0(UnkSoundMgr* mgr, u32 id, UnkSoundGroups_la5f3b0 groups, f32 value) {
    fn_7100108b90(reinterpret_cast<char*>(mgr), id, reinterpret_cast<const UnkSoundHandle_b46a1&>(groups), value);
}

inline void SetLowPass_la5f3b0(UnkSoundMgr* mgr, UnkSoundGroups_la5f3b0 groups, u32 value, f32 time) {
    fn_7100108c2c(mgr, &groups.bits, value, time);
}

inline void ClearReverb_la5f3b0(UnkSoundMgr* mgr, UnkSoundGroups_la5f3b0 groups, f32 time) {
    fn_7100108be8(mgr, &groups.bits, time);
}

// CLEANUP(steering): padding: the unit's unwritten 56 bytes of statics between the sound groups and their guard
void fn_7100a5f3b0(UnkTriggerComponent_ovb0067* component, bool active) {
    UnkTriggerSound_la5f3b0* self = reinterpret_cast<UnkTriggerSound_la5f3b0*>(component);
    if (!self->field_0x49 || self->field_0x48 == active)
        return;
    static const UnkSoundGroupBits_la5f3b0 s_groups(0x61);
    if (active) {
        fn_7100d8e274(EnvironmentManager_la5f3b0());
        SetReverb_la5f3b0(g_unk_7101d4d820, self->field_0x40, 1, 0.2f);
        SetLowPass_la5f3b0(g_unk_7101d4d820, s_groups, fn_710010a8a0(self->field_0x44), 0.2f);
    } else {
        SetLowPass_la5f3b0(g_unk_7101d4d820, s_groups, 0, 0.2f);
        ClearReverb_la5f3b0(g_unk_7101d4d820, 1, 0.2f);
        fn_7100d8e280(EnvironmentManager_la5f3b0());
    }
    self->field_0x48 = active;
}

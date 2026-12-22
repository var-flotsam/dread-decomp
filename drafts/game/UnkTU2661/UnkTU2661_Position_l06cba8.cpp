// Unit 2661 (CCutscene::CTunableCutscene): finds the first cutscene entry fn_71010661a0 reports as started
// and gives the position of its actor's node named by fn_7101065a10. Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkTU2661.h"
#include "types.h"

using base::global::CStrId;

struct UnkNamedTreeOwner_l065a10;
CStrId fn_7101065a10(UnkNamedTreeOwner_l065a10* self);

struct UnkCutsceneActor_l06cba8 {
    u8 pad_0x0[0x228];
    void* field_0x228;  // 0x228
};

struct UnkCutsceneEntry_l06cba8 {
    u8 pad_0x0[0x18];
    UnkCutsceneActor_l06cba8* actor;  // 0x18
    u8 pad_0x20[0x10];

    bool IsStarted() {
        u8 started = 0;
        u8 second = 0;
        fn_71010661a0(reinterpret_cast<UnkSlotOwner_b0181*>(this), &started, &second);
        return started;
    }
};
static_assert(sizeof(UnkCutsceneEntry_l06cba8) == 0x30, "entry size");

struct UnkCutsceneEntryIter_l06cba8 {
    UnkCutsceneEntry_l06cba8* entry;

    UnkCutsceneEntry_l06cba8* operator->() const { return entry; }
    UnkCutsceneEntryIter_l06cba8& operator++() {
        ++entry;
        return *this;
    }
    bool operator==(const UnkCutsceneEntryIter_l06cba8& o) const { return entry == o.entry; }
    bool operator!=(const UnkCutsceneEntryIter_l06cba8& o) const { return entry != o.entry; }
};

struct UnkCutscene_l06cba8 {
    u8 pad_0x0[0x150];
    UnkCutsceneEntry_l06cba8* entries;  // 0x150
    u32 count;                          // 0x158

    UnkCutsceneEntryIter_l06cba8 Begin() { return {entries}; }
    UnkCutsceneEntryIter_l06cba8 End() { return {entries + count}; }
    // The first entry fn_71010661a0 reports as started, or End().
    UnkCutsceneEntryIter_l06cba8 FindStarted() {
        for (UnkCutsceneEntryIter_l06cba8 it = Begin(); it != End(); ++it)
            if (it->IsStarted())
                return it;
        return End();
    }
};

bool fn_710106cba8(UnkCutscene_l06cba8* self, base::math::Vector3* out) {
    UnkCutsceneEntryIter_l06cba8 it = self->FindStarted();
    if (it == self->End())
        return false;
    UnkCutsceneActor_l06cba8* actor = it->actor;
    if (!actor)
        return false;

    const u64 key =
        fn_7101065a10(static_cast<UnkNamedTreeOwner_l065a10*>(actor->field_0x228)).data->Key();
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

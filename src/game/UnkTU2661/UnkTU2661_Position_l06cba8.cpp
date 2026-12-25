// Unit 2661 (CCutscene::CTunableCutscene): finds the first cutscene entry fn_71010661a0 reports as started
// and gives the position of its actor's node named by fn_7101065a10.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

    // Whether it is started, and a second flag of its state.
    void Check(u8* started, u8* second) {
        *started = 0;
        *second = 0;
        fn_71010661a0(reinterpret_cast<UnkSlotOwner_b0181*>(this), started, second);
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
        UnkCutsceneEntryIter_l06cba8 it = Begin();
        if (it == End())
            return End();
        {
            u8 started;
            u8 second;
            it->Check(&started, &second);
            if (!started) {
                while (++it != End()) {
                    it->Check(&started, &second);
                    if (started)
                        break;
                }
            }
            if (started)
                return it;
        }
        return End();
    }
};

// The key a node is looked up with: its name's hash.
struct UnkNodeKey_l06cba8 {
    u64 hash;

    explicit UnkNodeKey_l06cba8(const CStrId& name) : hash(name.data->Key()) {}
};

bool fn_710106cba8(UnkCutscene_l06cba8* self, base::math::Vector3* out) {
    UnkCutsceneEntryIter_l06cba8 it = self->FindStarted();
    if (it == self->End())
        return false;
    UnkCutsceneActor_l06cba8* actor = it->actor;
    if (!actor)
        return false;

    UnkNodeKey_l06cba8 key(fn_7101065a10(static_cast<UnkNamedTreeOwner_l065a10*>(actor->field_0x228)));
    base::math::Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    fn_71011735e8(static_cast<UnkEntity*>(actor->field_0x228), &key, &m, 0);
    *out = base::math::Vector3(m.m[3], m.m[7], m.m[11]);
    return true;
}

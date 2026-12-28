// Unit 2584: updates every entry of a reference-counted list with the time step and removes the
// entries that have finished (inactive and out of time), moving the last entry into the gap.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkEntry_lf04520 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(f32 dt);
    u8 pad_0x8[0x18];
    f32 timeLeft;  // 0x20
    u8 active;     // 0x24
    u8 pad_0x25[0xb];
    u32 refCount;  // 0x30
};

struct UnkEntryOwner {
    u8 pad_0x0[0x30];
    UnkEntry_lf04520** data;  // 0x30
    u32 count;        // 0x38
};

static inline void ReleaseEntry(UnkEntry_lf04520* e) {
    if (e && --e->refCount == 0)
        e->vf_0x8();
}

static inline void AssignEntry(UnkEntry_lf04520*& dst, UnkEntry_lf04520* const& src) {
    UnkEntry_lf04520* p = src;
    if (p) {
        ++p->refCount;
        UnkEntry_lf04520* old = dst;
        if (old && --old->refCount == 0)
            old->vf_0x8();
        dst = p;
    }
}

struct UnkHearingSource_b49;

void fn_7100f04520(UnkHearingSource_b49* owner, f32 dt) {
    auto* self = reinterpret_cast<UnkEntryOwner*>(owner);
    if (self->count == 0)
        return;
    UnkEntry_lf04520** it = self->data;
    do {
        (*it)->vf_0x18(dt);
        UnkEntry_lf04520* e = *it;
        if (e->active || e->timeLeft > 0.0f) {
            ++it;
            continue;
        }
        u32 idx = static_cast<u32>(it - self->data);
        u32 count = self->count;
        if (idx < count) {
            --count;
            if (idx < count) {
                ReleaseEntry(self->data[idx]);
                UnkEntry_lf04520** d = self->data;
                d[idx] = nullptr;
                AssignEntry(d[idx], d[count]);
            }
            if (self->count > count) {
                for (u64 i = count; i < self->count; ++i)
                    ReleaseEntry(self->data[i]);
            }
            self->count = count;
        }
        it = self->data + idx;
    } while (self->data + self->count != it);
}

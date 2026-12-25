// CGrappleBeamComponent unit (1277): adds a target to the 16 nearest kept in a fixed array, then sorts them
// nearest first (fn_710081ccd0); returns 1 added, 3 added and now full, 2 the array was full.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/UnkCountedArray.h"
#include "base/math/CVectorOps.h"
#include "game/CAbilityShinespark.h"
#include "types.h"

using base::math::CVector3D;

struct UnkObj_710081ccd0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual u32 vf_0x58();
};

struct UnkRefCounted_l81c834 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Delete();
    s32 ref_count;
    UnkObj_710081ccd0* field_0x10;
};

// A counted reference, assigned out of line.
struct UnkHandleA_l81c834 {
    UnkRefCounted_l81c834* ptr;

    UnkHandleA_l81c834& operator=(const UnkHandleA_l81c834& o) asm("fn_71002a5d1c");
};

// A position, copied member by member.
struct UnkTargetPos_l81c834 {
    f32 x;
    f32 y;

    UnkTargetPos_l81c834& operator=(const UnkTargetPos_l81c834& o) {
        x = o.x;
        y = o.y;
        return *this;
    }
};

struct UnkEntry_l81c834 {
    UnkHandleA_l81c834 a;
    UnkHandleA_l81c834 b;
    u32 field_0x10;
    UnkTargetPos_l81c834 pos;
    u32 field_0x1c;
    u32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u32 field_0x38;
    u32 field_0x3c;
    u32 field_0x40;

    UnkEntry_l81c834& operator=(const UnkEntry_l81c834& o) {
        if (&o != this) {
            a = o.a;
            b = o.b;
            field_0x10 = o.field_0x10;
            pos = o.pos;
            field_0x1c = o.field_0x1c;
            field_0x20 = o.field_0x20;
            field_0x24 = o.field_0x24;
            field_0x28 = o.field_0x28;
            field_0x2c = o.field_0x2c;
            field_0x30 = o.field_0x30;
            field_0x34 = o.field_0x34;
            field_0x38 = o.field_0x38;
            field_0x3c = o.field_0x3c;
            field_0x40 = o.field_0x40;
        }
        return *this;
    }
};
static_assert(sizeof(UnkEntry_l81c834) == 0x48, "");

// The comparator's mask: a copy takes only the words in use.
struct UnkMask_l81c834 {
    u32 count;
    u32 words[2];

    UnkMask_l81c834(const UnkMask_l81c834& o) {
        const u32* src = o.words;
        u32 n = o.count;
        memcpy(words, src, n * sizeof(u32));
        count = n;
    }
};

static inline bool Near_710081ccd0(const f32& x, const f32& y) {
    return x - 0.1f <= y && x + 0.1f >= y;
}

// Nearest to a point first; of two at the same distance, one whose object has a bit of the mask first.
struct UnkCmp_l81c834 {
    CVector3D pos;
    UnkMask_l81c834 mask;

    UnkCmp_l81c834(const UnkCmp_l81c834& o) : pos{o.pos.x, o.pos.y, o.pos.z}, mask(o.mask) {}

    bool Has(const UnkEntry_l81c834& e) const {
        return (e.a.ptr->field_0x10->vf_0x58() & mask.words[0]) != 0;
    }
    bool operator()(const UnkEntry_l81c834& a, const UnkEntry_l81c834& b) const {
        CVector3D pb = {b.pos.x, b.pos.y, 0.0f};
        f32 db = DistanceSq(pos, pb);
        CVector3D pa = {a.pos.x, a.pos.y, 0.0f};
        f32 da = DistanceSq(pos, pa);
        f32 dab = DistanceSq(pb, pa);
        if (Near_710081ccd0(dab, 0.0f)) {
            bool ha = Has(a);
            bool hb = Has(b);
            if (ha && !hb)
                return true;
            if (!ha && hb)
                return false;
        }
        return da < db;
    }
};

struct UnkEntry_710081ccd0;  // the entry and the comparator, as the sort has them
struct UnkCmp_710081ccd0;
void fn_710081ccd0(UnkEntry_710081ccd0* first, UnkEntry_710081ccd0* last, UnkCmp_710081ccd0& cmp);

// Sorts with a copy of the comparator, as std::sort takes it.
static inline void Sort_l81c834(UnkEntry_l81c834* first, UnkEntry_l81c834* last, UnkCmp_l81c834 cmp) {
    fn_710081ccd0(reinterpret_cast<UnkEntry_710081ccd0*>(first), reinterpret_cast<UnkEntry_710081ccd0*>(last),
                  reinterpret_cast<UnkCmp_710081ccd0&>(cmp));
}

// What adding a target did.
struct UnkTargetAdded_l81c834 {
    u32 value;

    explicit UnkTargetAdded_l81c834(u32 v) : value(v) {}
    UnkTargetAdded_l81c834(const UnkTargetAdded_l81c834& o) : value(o.value) {}
};

using UnkTargetArray_l81c834 = base::UnkCountedArray<UnkEntry_l81c834, 16>;

// Copies `entry` into the first free slot, if there is one.
static inline UnkTargetAdded_l81c834 Append(UnkTargetArray_l81c834& targets, const UnkEntry_l81c834& entry) {
    s32 room = 16 - targets.count;
    if (room <= 0)
        return UnkTargetAdded_l81c834(2);
    fn_7100331c7c(&targets.storage[targets.count * sizeof(entry)], &entry);
    ++targets.count;
    return UnkTargetAdded_l81c834(room == 1 ? 3 : 1);
}

// The 16 nearest targets and the comparator that orders them.
struct UnkTargets_l81c834 {
    void** vtable;
    UnkTargetArray_l81c834 targets;  // 0x8
    UnkCmp_l81c834 cmp;           // 0x48c
};
static_assert(__builtin_offsetof(UnkTargets_l81c834, cmp) == 0x48c, "");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
UnkTargetAdded_l81c834 fn_710081c834(UnkTargets_l81c834* self, const UnkEntry_l81c834& entry) {
    UnkTargetAdded_l81c834 result = Append(self->targets, entry);
    if (result.value == 2) {
        u32 last = self->targets.count - 1;
        UnkEntry_l81c834* entries = self->targets.begin();
        // Faithful to the original: the last entry is assigned to itself, not replaced by `entry`.
        if (self->cmp(entry, entries[last]))
            entries[self->targets.count - 1] = entries[last];
    }
    Sort_l81c834(self->targets.begin(), self->targets.end(), self->cmp);
    return result;
}

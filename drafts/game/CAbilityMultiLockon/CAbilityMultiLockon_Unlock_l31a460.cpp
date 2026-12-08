// CAbilityMultiLockon's unit: releases one locked target. The lock count is reset (with its sound
// timelines) unless the missile gun still has room, the target's marks are cleared, and its record is
// swapped with the last one and dropped. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU365.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkMissileBaseGun_b45a2;
struct UnkMultiLockon_ovb0092;

s32 fn_710084f828(UnkMissileBaseGun_b45a2* self);
void fn_710031a13c(UnkMultiLockon_ovb0092* self, UnkActor* actor, bool flag);

// The lock-count timelines, one per count, and the reset ones.
extern const u64 g_unk_7101648dd0[];
extern const u64 g_unk_7101648e18;
extern const u64 g_unk_7101648e00;
extern const u64 g_unk_7101648e08;

struct UnkLockonGun_l31a460 {
    virtual const base::reflection::CClass* vf_0x0();
};

struct UnkBillboard_l31a460 {
    virtual const base::reflection::CClass* vf_0x0();
};

void fn_7100725aa8(UnkBillboard_l31a460* self, UnkWeakTarget* target);

struct UnkLockonTarget_l31a460 {
    u8 pad_0x0[0x2a0];
    UnkBillboard_l31a460* billboard;
};

struct UnkLockonOwner_l31a460 {
    u8 pad_0x0[0x2a8];
    UnkComponent_710035131c* gun;
};

static inline UnkWeakTarget* Get_l31a460(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline void Drop_l31a460(WeakHandle* handle) {
    if (handle && --handle->ref_count == 0)
        handle->vf_0x10();
}

// The handle of the locked actor.
struct UnkLockonOwnerRef_l31a460 {
    WeakHandle* p;
    UnkLockonOwnerRef_l31a460& operator=(const UnkLockonOwnerRef_l31a460& other) {
        fn_710031d208(reinterpret_cast<base::CountedRef*>(this), reinterpret_cast<const base::CountedRef*>(&other));
        return *this;
    }
    ~UnkLockonOwnerRef_l31a460() { Drop_l31a460(p); }
};

// The handle of the locked point.
struct UnkLockonPointRef_l31a460 {
    WeakHandle* p;
    UnkLockonPointRef_l31a460& operator=(const UnkLockonPointRef_l31a460& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
    ~UnkLockonPointRef_l31a460() { Drop_l31a460(p); }
};

// A reference held while the marks are cleared.
struct UnkHold_l31a460 {
    WeakHandle* p;
    UnkHold_l31a460(WeakHandle* h) : p(h) {
        if (p)
            ++p->ref_count;
    }
    ~UnkHold_l31a460() { Drop_l31a460(p); }
};

struct UnkLockonRecord_l31a460 {
    UnkLockonOwnerRef_l31a460 owner;
    UnkLockonPointRef_l31a460 point;
    u32 field_0x10;
    s32 cost;
    UnkActor* actor;
    u64 field_0x20;
    bool marked;
};

struct UnkMultiLockon_l31a460 {
    u8 pad_0x0[0x390];
    s32 lock_count;
    u8 pad_0x394[0x600 - 0x394];
    UnkLockonOwner_l31a460* owner;
    u8 pad_0x608[0x60c - 0x608];
    u32 count;
    UnkLockonRecord_l31a460 records[1];

    UnkLockonRecord_l31a460* begin() { return records; }
    UnkLockonRecord_l31a460* end() { return &records[count]; }

    void Resize(u32 n) {
        if (n < count) {
            for (u32 i = n; i < count; ++i)
                records[i].~UnkLockonRecord_l31a460();
        } else if (n > count) {
            __builtin_memset(&records[count], 0, (u64)(n - count) * sizeof(UnkLockonRecord_l31a460));
        }
        count = n;
    }
};
static_assert(__builtin_offsetof(UnkMultiLockon_l31a460, records) == 0x610, "UnkMultiLockon_l31a460 layout");

void fn_710031a460(UnkMultiLockon_l31a460* self, UnkActor* actor, bool flag) {
    auto* gun = static_cast<UnkLockonGun_l31a460*>(fn_710083cd30(self->owner->gun));
    if (gun && !fn_710009d50c(gun->vf_0x0(), fn_710084bb24()))
        gun = nullptr;

    for (UnkLockonRecord_l31a460& entry : *self) {
        UnkLockonRecord_l31a460* record = &entry;
        if (record->actor != actor)
            continue;

        if (!gun || self->lock_count > 4 ||
            fn_710084f828(reinterpret_cast<UnkMissileBaseGun_b45a2*>(gun)) <= self->lock_count * 3 + 2) {
            fn_7100d7c94c(reinterpret_cast<UnkActor*>(self->owner), &g_unk_7101648dd0[self->lock_count]);
            fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_7101648e18, false);
        }

        if (WeakHandle* handle = record->owner.p) {
            if (UnkWeakTarget* target = handle->target) {
                UnkBillboard_l31a460* billboard = reinterpret_cast<UnkLockonTarget_l31a460*>(target)->billboard;
                if (billboard && fn_710009d50c(billboard->vf_0x0(), fn_7100723914())) {
                    fn_7100725aa8(billboard, Get_l31a460(record->point.p));
                } else {
                    UnkHold_l31a460 hold(record->owner.p);
                    UnkLockonRecord_l31a460* last = self->records + self->count;
                    for (UnkLockonRecord_l31a460* it = self->records; it != last; ++it) {
                        UnkWeakTarget* mine = Get_l31a460(hold.p);
                        UnkWeakTarget* other = Get_l31a460(it->owner.p);
                        if ((!mine || other == mine) && it->marked) {
                            it->marked = false;
                            fn_7100d7c94c(it->actor, &g_unk_7101648e00);
                            fn_7100d7c828(it->actor, &g_unk_7101648e08, false);
                        }
                    }
                }
            }
        }

        fn_710031a13c(reinterpret_cast<UnkMultiLockon_ovb0092*>(self), record->actor, flag);
        self->lock_count -= record->cost;

        // Swap the record with the last one and drop the last.
        UnkLockonRecord_l31a460* back = &self->records[self->count];
        UnkLockonRecord_l31a460* found = self->records;
        for (; found != back; ++found) {
            if (found->actor == record->actor)
                break;
        }
        if (found != back - 1)
            *found = back[-1];
        self->Resize(self->count - 1);
        return;
    }
}

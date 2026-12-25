// CWeaponMovement unit (tools/tu_map.py unit 1624): drops the hits whose actor still has what fn_7100286ad4 looks
// up from the hit list at +0x450, keeping the others in order.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <algorithm>
#include <new>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CSamusGunComponent.h"
#include "game/UnkTU357.h"
#include "../../game_s7/UnkIter.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// The counted reference to the hit actor's weak handle; assigned through the shared handle assignment.
struct UnkHitActorRef_lac77c4 {
    WeakHandle* handle;

    UnkHitActorRef_lac77c4() : handle(nullptr) {}
    UnkHitActorRef_lac77c4& operator=(const UnkHitActorRef_lac77c4& other) {
        fn_710031d208(reinterpret_cast<base::CountedRef*>(this), reinterpret_cast<const base::CountedRef*>(&other));
        return *this;
    }
    ~UnkHitActorRef_lac77c4() {
        if (WeakHandle* p = handle) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

static const s32 kNoPart = -0x7fffffff - 1;

// One entry of the hit list.
struct UnkWeaponHit_lac77c4 {
    UnkHitActorRef_lac77c4 actor;
    s32 field_0x8;
    s32 field_0xc;
    f32 field_0x10;

    UnkWeaponHit_lac77c4() : field_0x8(kNoPart), field_0xc(kNoPart), field_0x10(3.40282347e+38f) {}
};
static_assert(sizeof(UnkWeaponHit_lac77c4) == 0x18, "UnkWeaponHit_lac77c4 layout");

using UnkWeaponHits_lac77c4 = base::global::CRntVector<UnkWeaponHit_lac77c4>;

struct UnkWeaponMovement_lac77c4 {
    u8 pad_0x0[0x450];
    UnkWeaponHits_lac77c4 hits;  // 0x450
};

// Grows the array with default hits or destroys the hits past `n`.
static inline void Resize(UnkWeaponHits_lac77c4* hits, u32 n) {
    if (hits->count < n) {
        fn_710085c338(reinterpret_cast<base::global::CRntVector<UnkGunShot_ovb0070>*>(hits), n);
        for (u32 i = hits->count; i < n; ++i)
            new (&hits->data[i]) UnkWeaponHit_lac77c4();
        hits->count = n;
    } else if (hits->count > n) {
        for (u64 i = n; i < hits->count; ++i)
            hits->data[i].~UnkWeaponHit_lac77c4();
        hits->count = n;
    }
}

void fn_7100ac77c4(UnkWeaponMovement_lac77c4* self) {
    UnkWeaponHits_lac77c4* hits = &self->hits;
    UnkIter<UnkWeaponHit_lac77c4> begin{hits->data};
    UnkIter<UnkWeaponHit_lac77c4> end{hits->data + hits->count};
    UnkIter<UnkWeaponHit_lac77c4> kept = std::remove_if(begin, end, [](const UnkWeaponHit_lac77c4& hit) {
        UnkWeakTarget* actor = hit.actor.Get();
        return actor && fn_7100286ad4(actor);
    });
    Resize(hits, kept.p - hits->data);
}

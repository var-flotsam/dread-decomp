// build-flags: debug-info
// Unit 2562 (CLogicDroppedItemManager): one frame of a dropped item: runs its time out, flies it off where it
// spawned, pulls it to the player (by itself or while the gun charges), with a sound that follows the pull, and hands
// it over once it is there.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include <algorithm>

#include "base/UnkNoArg.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/CDropComponent.h"
#include "game/CDroppableComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CPickable.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkDroppableTunable.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU53.h"
#include "game/UnkVec3fOps.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassForceBringDropsTrack.h"
#include "reflected/CDropComponent/CTunableDropComponent.h"
#include "reflected/CGunComponent.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkPickableParts;
struct UnkPickable_lf062e8;

__attribute__((visibility("hidden"))) extern const u64 g_unk_710164be20;

// A dropped item's slot (a CPickable; more of it in src/game/CPickable/fn_7100f05ce0.cpp).
struct UnkDropSlot_le2c5b0 {
    u8 pad_0x0[0x34];
    bool field_0x34;     // flying off where it spawned
    Vector3 field_0x38;  // the direction of that flight
    f32 field_0x44;      // and its speed
    f32 field_0x48;
    f32 field_0x4c;  // the time so far
    f32 field_0x50;  // when it runs out
    f32 field_0x54;  // when it starts to blink
    void* field_0x58;
    bool field_0x60;
    f32 field_0x64;      // the speed of the pull
    Vector3 field_0x68;  // and its direction
    bool field_0x74;
    u8 pad_0x75[0x7c - 0x75];
    Vector3 pos;         // 0x7c
    Vector3 field_0x88;  // the offset from the player it is pulled to
    bool field_0x94;
    f32 field_0x98;
    bool field_0x9c;
    f32 alpha;  // 0xa0
    f32 field_0xa4;
    bool field_0xa8;
    u8 field_0xa9;
    u8 pad_0xaa[0xb0 - 0xaa];
    WeakHandle* field_0xb0;
    CStrId field_0xb8;
    u8 pad_0xc0[0xe8 - 0xc0];
    u64 field_0xe8;  // the handle of its item, ~0 for none
};
static_assert(sizeof(UnkDropSlot_le2c5b0) == 0xf0, "layout");
static_assert(__builtin_offsetof(UnkDropSlot_le2c5b0, field_0xb0) == 0xb0, "layout");

// An item's record (0x78 bytes): its offset position, a counter and a changed flag.
struct UnkDropItem_le2c5b0 {
    f32 x, y, z;  // 0x0
    u32 count;    // 0xc
    u8 pad_0x10[0x18];
    u8 flag;  // 0x28
    u8 pad_0x29[0x4f];
};
static_assert(sizeof(UnkDropItem_le2c5b0) == 0x78, "layout");

using UnkDropItemMap_le2c5b0 = base::global::CRntSmallDictionary<u64, UnkDropItem_le2c5b0>;

struct UnkDropPull_le2c5b0 {
    bool field_0x0;  // whether the slot's own limit counts
    f32 field_0x4;   // the pull's acceleration past that limit
};

struct UnkDropManager_le2c5b0 {
    bool field_0x0;
    u8 pad_0x1[0x7820 - 0x1];
    base::snd::SoundHandle sound;  // 0x7820
    u8 field_0x7830[0x7888 - 0x7830];
    UnkDropPull_le2c5b0 field_0x7888;
    u8 pad_0x7890[0xa0c8 - 0x7890];
    UnkDropItemMap_le2c5b0 items;  // 0xa0c8
};
static_assert(__builtin_offsetof(UnkDropManager_le2c5b0, items) == 0xa0c8, "layout");

struct UnkLife_le2c5b0 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};
struct UnkState_le2c5b0 {
    u8 pad_0x0[0x10];
    s32 field_0x10;
};
struct UnkStates_le2c5b0 {
    u8 pad_0x0[0x50];
    UnkState_le2c5b0* field_0x50;
};
struct UnkActor_le2c5b0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1b8 - 0x68];
    UnkLife_le2c5b0* life;  // 0x1b8
    u8 pad_0x1c0[0x220 - 0x1c0];
    UnkAnimationComponent* animation;  // 0x220
    void* model;                       // 0x228
    u8 pad_0x230[0x2b0 - 0x230];
    UnkStates_le2c5b0* field_0x2b0;

    Vector3 Position() const { return Vector3(x, y, z); }
};

char* fn_7100f0623c(char* p0, f32 f0);
char* fn_7100f05f5c(char* p0, u32 p1);
void fn_7100f061a8(UnkPickableParts* self, f32 alpha);
void fn_7100f06274(UnkDropSlot_ovb0208* slot);
base::math::Vector3 fn_7100f062e8(UnkPickable_lf062e8* self);
bool fn_7100f060f0(UnkDropSlot_ovb0208* slot, Vector3* out);
bool fn_7100f0614c(UnkDropSlot_ovb0208* slot, Vector3* out);
void fn_7100f06128(UnkDropSlot_ovb0208* slot, const Vector3* pos);
void fn_7100f06184(UnkDropSlot_ovb0208* slot, const Vector3* pos);
void fn_7100e2d67c(void* self, UnkDropSlot_ovb0208* slot);
void fn_7100e2d80c(void* self, UnkDropSlot_ovb0208* slot, void* actor, bool flag);
bool fn_7100e2d93c(UnkNoArg, const CVector2D* a, const CVector2D* b);
void fn_7100126550(const UnkSegment2D* seg1, const UnkSegment2D* seg2, f32* dist, f32* s, f32* t,
                   CVector2D* closest1, CVector2D* closest2);

inline f32 Clamp_le2c5b0(const f32& v, const f32& lo, const f32& hi) {
    if (v <= lo)
        return lo;
    if (v >= hi)
        return hi;
    return v;
}

static inline bool IsNear(f32 value, f32 target) {
    const f32 eps = 0.001f;
    return value - eps <= target && value + eps >= target;
}

static inline UnkDropSlot_ovb0208* AsSlot(UnkDropSlot_le2c5b0* slot) {
    return reinterpret_cast<UnkDropSlot_ovb0208*>(slot);
}

static inline UnkActor_le2c5b0* Player() {
    return reinterpret_cast<UnkActor_le2c5b0*>(fn_7100dec788(g_unk_7101d47310));
}

static inline bool ModelPoint(void* model, const u64* name, Vector3* out) {
    return fn_710117364c(model, name, reinterpret_cast<UnkGrappleAnswer_b50*>(out));
}

static inline void SetAlpha(UnkDropSlot_le2c5b0* slot, f32 alpha) {
    fn_7100f061a8(reinterpret_cast<UnkPickableParts*>(slot), alpha);
}

static inline void MoveTo(UnkDropSlot_le2c5b0* slot, const Vector3& pos) {
    fn_7100f06034(reinterpret_cast<UnkPickable*>(slot), &pos.x);
}

// Moves the slot from `from`, and turns its flag over when the way crosses the collision.
static inline void MovePulled(UnkDropSlot_le2c5b0* slot, const Vector3& from, const Vector3& pos) {
    MoveTo(slot, pos);
    if (fn_7100e2d93c(UnkNoArg(), reinterpret_cast<const CVector2D*>(&from), reinterpret_cast<const CVector2D*>(&pos)))
        slot->field_0x74 = !slot->field_0x74;
}

// `from` moved by `distance` along `way`.
static inline Vector3 Moved_le2c5b0(const Vector3& from, const Vector3& way, f32 distance) {
    const Vector3 step = way * distance;
    return from + step;
}

// Applies the slot's position to the item registered for its handle.
static inline void ApplySlot(UnkDropManager_le2c5b0* self, UnkDropSlot_le2c5b0* slot) {
    u64 handle = slot->field_0xe8;
    if (handle == ~0ull)
        return;
    UnkDropItem_le2c5b0* item = self->items.Find(handle);
    if (item == self->items.End())
        return;
    f32 sx = slot->pos.x, sy = slot->pos.y, sz = slot->pos.z;
    if (--item->count != 0) {
        item->x -= sx;
        item->y -= sy;
        item->z -= sz;
    } else {
        item->x = g_unk_710164779c.x;
        item->y = g_unk_710164779c.y;
        item->z = g_unk_710164779c.z;
    }
    item->flag = 1;
}

static inline UnkSound* SoundOf(const base::snd::SoundHandle& handle) {
    if (handle.ref && handle.ref->serial == handle.serial && handle.serial != -1)
        return handle.ref->object;
    return nullptr;
}

static inline void StopSound(UnkDropManager_le2c5b0* self) {
    if (SoundOf(self->sound)) {
        fn_7100105a80(SoundOf(self->sound), 0.2f, 0.0f);
        fn_7100105034(SoundOf(self->sound));
        self->sound = g_unk_7108b6c460;
    }
}

static inline void SetSoundLevel(UnkDropManager_le2c5b0* self, f32 level) {
    if (SoundOf(self->sound)) {
        fn_7100105d34(reinterpret_cast<UnkInterp_7100105d34*>(SoundOf(self->sound)), Clamp_le2c5b0(level, 0.06f, 1.0f),
                      false, 0.2f);
        fn_7100105da8(reinterpret_cast<UnkInterp_7100105d34*>(SoundOf(self->sound)),
                      Clamp_le2c5b0(level + 1.0f, 0.0f, 2.0f), 0.2f);
    }
}

// Hands the item to the player when it is within 50 units and the slot allows it.
static inline bool TakeIfNear(UnkDropManager_le2c5b0* self, UnkDropSlot_le2c5b0* slot, UnkActor_le2c5b0* player,
                              f32 square_distance) {
    if (!(square_distance < 2500.0f) || slot->field_0x9c)
        return false;
    fn_7100e2d80c(self, AsSlot(slot), player, true);
    StopSound(self);
    return true;
}

// A position without its z, projected out of line.
struct UnkFlatPoint_le2c5b0 : CVector2D {
    explicit UnkFlatPoint_le2c5b0(const Vector3& v) { fn_710007b430(this, reinterpret_cast<const CVector3D*>(&v)); }
};

// Whether the player's gun, being charged, pulls the item.
static inline bool IsPulledByGun(const UnkActor_le2c5b0* player, const CGunComponent* gun, bool allowed,
                                 bool spawning) {
    if (!gun || !allowed || !gun->charge_shown)
        return false;
    if (!(gun->charge_max_time - gun->charge_min_time > 0.0f))
        return false;
    if (player->field_0x2b0 && player->field_0x2b0->field_0x50 && player->field_0x2b0->field_0x50->field_0x10 == 3)
        return false;
    if (player->animation && fn_710117b348(player->animation, fn_7100d18d48()))
        return false;
    return !spawning;
}

void fn_7100e2c5b0(void* self_, f32 dt, UnkDropSlot_ovb0208* slot_) {
    UnkDropManager_le2c5b0* self = static_cast<UnkDropManager_le2c5b0*>(self_);
    UnkDropSlot_le2c5b0* slot = reinterpret_cast<UnkDropSlot_le2c5b0*>(slot_);
    UnkActor_le2c5b0* player = Player();
    Vector3 target(0.0f, 0.0f, 0.0f);
    if (UnkActor_le2c5b0* actor = Player()) {
        target = actor->Position();
        if (void* model = actor->model)
            ModelPoint(model, &g_unk_710164be20, &target);
    }

    f32 fade = slot->field_0xa4;
    fade = dt * 10.0f + fade;
    fn_7100f0623c(reinterpret_cast<char*>(slot), fade < 1.0f ? fade : 1.0f);

    // Held at a point of another actor's model.
    UnkActor_le2c5b0* holder =
        slot->field_0xb0 ? reinterpret_cast<UnkActor_le2c5b0*>(slot->field_0xb0->target) : nullptr;
    if (holder && slot->field_0xb8.data != &g_string_pool->empty) {
        Vector3 at(0.0f, 0.0f, 0.0f);
        if (void* model = holder->model) {
            const u64 name = slot->field_0xb8.data->string.key;
            if (ModelPoint(model, &name, &at)) {
                MoveTo(slot, at);
                if (player->life->field_0x70 == 2) {
                    fn_7100f05fb4(AsSlot(slot), false);
                    ApplySlot(self, slot);
                } else {
                    TakeIfNear(self, slot, player, Clamp_le2c5b0(DistanceSq(target, at), 0.0f, 16000000.0f));
                }
                return;
            }
        }
    }

    if (self->field_0x0)
        slot->field_0x4c += dt;
    if (slot->field_0x50 > 0.0f && slot->field_0x4c > slot->field_0x50) {
        fn_7100e2d67c(self, AsSlot(slot));
        return;
    }
    if (slot->field_0x54 > 0.0f && slot->field_0x4c > slot->field_0x54) {
        if (!slot->field_0x58) {
            const f32 length = slot->field_0x50 - slot->field_0x54;
            SetAlpha(slot, fn_7100076020((slot->field_0x4c - slot->field_0x54) / length, "iqs"));
        } else if (!slot->field_0x60) {
            fn_7100f06274(AsSlot(slot));
            fn_7100f05fb4(AsSlot(slot), true);
        }
    }

    const UnkDroppableTunable& tunable = g_tunable_droppable_billboard;
    if (!tunable.bAbsorbDissolvingPickables) {
        if (slot->field_0x60 || !player)
            return;
    } else if (!player) {
        return;
    }
    if (player->life->field_0x70 == 2)
        return;

    const UnkDropPull_le2c5b0& pull = self->field_0x7888;
    const CGunComponent* gun = static_cast<const CGunComponent*>(fn_71007bad34(player));
    const Vector3 offset = slot->field_0x88;
    Vector3 goal = offset + target;
    const Vector3 from = slot->pos;
    const Vector3 old = slot->pos;
    const Vector3 at = fn_7100f062e8(reinterpret_cast<UnkPickable_lf062e8*>(slot));
    f32 square_distance = DistanceSq(goal, at);
    Vector3 last_at(0.0f, 0.0f, 0.0f);
    Vector3 last_goal(0.0f, 0.0f, 0.0f);
    if (fn_7100f060f0(AsSlot(slot), &last_at) && fn_7100f0614c(AsSlot(slot), &last_goal)) {
        // The closest the two came to each other on the way here.
        const UnkSegment2D at_way(UnkFlatPoint_le2c5b0(last_at), UnkFlatPoint_le2c5b0{at});
        const UnkSegment2D goal_way(UnkFlatPoint_le2c5b0(last_goal), UnkFlatPoint_le2c5b0{goal});
        f32 distance, s, t;
        CVector2D closest1 = {0.0f, 0.0f};
        CVector2D closest2 = {0.0f, 0.0f};
        fn_7100126550(&at_way, &goal_way, &distance, &s, &t, &closest1, &closest2);
        square_distance = std::min(square_distance, distance);
    }
    fn_7100f06128(AsSlot(slot), &at);
    fn_7100f06184(AsSlot(slot), &goal);

    if (square_distance < 40000.0f && !(IsNear(slot->field_0x88.x, 0.0f) && IsNear(slot->field_0x88.y, 0.0f) &&
                                        IsNear(slot->field_0x88.z, 0.0f))) {
        goal = target;
        square_distance = DistanceSq(goal, at);
    }

    f32 limit;
    if (pull.field_0x0)
        limit = slot->field_0xa8 ? 17446744073709551615.0f : slot->field_0x98;
    else
        limit = 160000.0f;

    const Vector3 direction = Normalized(goal - at);
    const f32 clamped = Clamp_le2c5b0(square_distance, 0.0f, 16000000.0f);
    if (TakeIfNear(self, slot, player, clamped))
        return;

    const f32 least = slot->field_0x48;
    const f32 most = least * 1.5f;
    const f32 min_time = Clamp_le2c5b0((160000.0f - square_distance) * 0.000002f + least, least, most);
    const bool spawning = slot->field_0x34 && (slot->field_0x4c < tunable.fTimeToBeCollectible ||
                                               (square_distance > 20000.0f && slot->field_0x4c < min_time));
    bool pulled = square_distance < limit && !spawning;
    if (slot->field_0x94) {
        if (slot->field_0x64 < 1000.0f)
            slot->field_0x64 = 1000.0f;
        pulled = true;
    }
    UnkTrackQuery query = {CCharClassForceBringDropsTrack::refl_GetClass(), nullptr, -1.0f};
    if (player->animation) {
        fn_710117b08c(player->animation, &query);
        pulled |= query.result != nullptr;
    }
    const bool pulled_by_gun =
        square_distance < tunable.fMaxSqrDistanceToAbsorb && IsPulledByGun(player, gun, slot->field_0xa9 & 1, spawning);

    const Vector3 start(old.x, old.y, old.z);
    if (pulled || pulled_by_gun) {
        if (slot->field_0x9c) {
            const f32 alpha = slot->alpha - g_tunable_drop_component.fTimeToFade * dt;
            if (alpha > 0.0f)
                SetAlpha(slot, alpha);
            else
                fn_7100e2d67c(self, AsSlot(slot));
            return;
        }
        slot->field_0x34 = false;
        slot->field_0x4c = 0.0f;
        fn_7100f05f5c(reinterpret_cast<char*>(slot), true);
        if (!slot->field_0x58)
            SetAlpha(slot, 1.0f);

        f32 speed;
        if (pulled) {
            slot->field_0x64 /= 0.85f;
            f32 acceleration = 3000.0f;
            if (pull.field_0x0 && square_distance >= limit)
                acceleration = pull.field_0x4;
            if (query.result)
                acceleration *= static_cast<const CCharClassForceBringDropsTrack*>(query.result)->fSpeedIncrementFactor;
            speed = Clamp_le2c5b0(slot->field_0x64 + acceleration * dt, 0.0f,
                                  (16001000.0f - clamped) / 16000000.0f * 1700.0f);
        } else {
            const f32 range = gun->charge_max_time - gun->charge_min_time;
            if (range == 0.0f) {
                speed = 0.0f;
            } else {
                const f32 most_speed = (16001000.0f - clamped) / 16000000.0f * 1700.0f;
                speed = most_speed * Clamp_le2c5b0((gun->charge_time - gun->charge_min_time) / range, 0.0f, 1.0f);
            }
        }
        const Vector3 pos = direction * speed * dt + start;
        MovePulled(slot, from, pos);

        if (!SoundOf(self->sound)) {
            if (UnkActor_le2c5b0* actor = Player())
                self->sound =
                    fn_7100d7c45c(reinterpret_cast<UnkEntityWithSound*>(actor), self->field_0x7830, nullptr, 0);
        }
        SetSoundLevel(self, pulled ? 0.2f : gun->charge_time - gun->charge_min_time);
        slot->field_0x64 = speed;
        slot->field_0x68 = direction;
        return;
    }

    if (slot->field_0x34) {
        const f32 speed =
            Clamp_le2c5b0(slot->field_0x44 * tunable.fSpawnSpeedFactor, 0.0f, tunable.fMaxSpawnVelocity) * dt;
        slot->field_0x44 -= speed;
        MoveTo(slot, Moved_le2c5b0(slot->pos, slot->field_0x38, speed));
        if (slot->field_0x44 < 10.0f)
            slot->field_0x34 = false;
        return;
    }

    if (slot->field_0x64 > 0.0f) {
        if (!slot->field_0x74)
            slot->field_0x64 *= 0.85f;
        const Vector3 pos = slot->field_0x68 * slot->field_0x64 * dt + start;
        MovePulled(slot, from, pos);
        SetSoundLevel(self, gun->charge_time);
    } else {
        StopSound(self);
    }
}

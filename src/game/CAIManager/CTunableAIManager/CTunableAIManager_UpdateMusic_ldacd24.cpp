// CTunableAIManager unit: the E.M.M.I. group's update. Picks the music and the levels of the two group sounds
// from the listed E.M.M.I.s' states, applies the stealth walk's volumes and the outside-room filter, then
// updates every listed E.M.M.I. with the slot of the nearest one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/snd/CSoundSystem.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/UnkSoundMgr.h"
#include "game/CActorComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CEmmyOverrideDeathPositionDef.h"
#include "game/CGrabComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkSoundHandle_b46a1.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU811.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "game_s2/UnkChargeComponent.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CEmmyAIComponent/CTunableEmmyAIComponent.h"
#include "reflected/CInputComponent/CTunableInputComponent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::global::StringPool;
using base::global::StringPoolEntry;

struct UnkAreaObject_lee29a0;
struct UnkEmmyStateAI_b0193;
struct UnkNamedObject_lee29a0;
struct UnkRangeAI_b0193;
struct UnkSoundSystemATK;
struct UnkSubAreaMgr_lee29a0;

extern UnkTunable g_tunable_input_component;
// The paths of the two group sounds.
extern const CFilePathStrId g_unk_71727bc7b8[2] __attribute__((visibility("hidden")));

base::CountedRef* fn_7100daddec(base::CountedRef* self, const base::CountedRef* other);
void fn_71000fbed8(UnkSoundSystemATK* self, s32 index, f32 value);
void fn_7100108b90(char* self, u32 id, const UnkSoundHandle_b46a1& handle, f32 value);
void fn_7100108be8(UnkSoundMgr* self, const u32* mask, f32 time);
f32 fn_710054bc28(UnkEmmyAI2_b62a3* self);
f32 fn_71005592ac(UnkRangeAI_b0193* self);
bool fn_71005593f0(UnkEmmyStateAI_b0193* self, bool force, u32 id, bool walking);
struct UnkEmmyAI_l559f64;
bool fn_7100559f64(UnkEmmyAI_l559f64* self, bool force, u32 slot);
void fn_7100d7c5d0(void* actor, UnkMask mask, f32 value);
void fn_7100dadb30(UnkNoArg, f32 level, const CFilePathStrId* path, base::snd::SoundHandle* handle);
UnkAreaObject_lee29a0* fn_7100ee29a0(UnkSubAreaMgr_lee29a0* self, const base::math::CVector2D* point, u32 mask,
                                     const UnkNamedObject_lee29a0* skipped);

// The state an E.M.M.I. reports, and the group's strongest one.
struct UnkGroupState_ldacd24 {
    s32 state;
    f32 field_0x4;
    f32 field_0x8;
    s32 slot;
    bool field_0x10;
    bool field_0x11;
    bool field_0x12;

    UnkGroupState_ldacd24()
        : state(g_unk_71726e1ee8), field_0x4(0.0f), field_0x8(0.0f), slot(-1), field_0x10(false), field_0x11(false),
          field_0x12(false) {}

    // Takes what is higher in `other`; whether the state was taken.
    bool Raise(const UnkGroupState_ldacd24& other) {
        bool raised = false;
        if (other.state >= state) {
            state = other.state;
            raised = true;
        }
        if (other.field_0x4 > field_0x4)
            field_0x4 = other.field_0x4;
        if (other.field_0x8 > field_0x8)
            field_0x8 = other.field_0x8;
        return raised;
    }
};

// The E.M.M.I. AI component.
struct UnkGroupAI_ldacd24 : UnkWeakTarget {
    u8 pad_0x8[0x30 - 0x8];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14c35 - 0x38];
    bool field_0x14c35;
    u8 pad_0x14c36[0x14c48 - 0x14c36];
    UnkGroupState_ldacd24 state;  // 0x14c48
    u8 pad_0x14c5c[0x27720 - 0x14c5c];
    u8 barrier;  // 0x27720: 1 while the barrier is up
    u8 pad_0x27721[0x29eec - 0x27721];
    s32 field_0x29eec;
};
static_assert(__builtin_offsetof(UnkGroupAI_ldacd24, field_0x29eec) == 0x29eec, "layout");

// A counted reference to one of them.
struct UnkGroupRef_ldacd24 {
    WeakHandle* ptr;

    UnkGroupRef_ldacd24() : ptr(nullptr) {}
    UnkGroupRef_ldacd24(const UnkGroupRef_ldacd24& other) : ptr(nullptr) { AssignRef(&ptr, other.ptr); }
    ~UnkGroupRef_ldacd24() {
        if (WeakHandle* p = ptr) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
    UnkGroupRef_ldacd24& operator=(const UnkGroupRef_ldacd24& other) {
        fn_7100daddec(reinterpret_cast<base::CountedRef*>(this), reinterpret_cast<const base::CountedRef*>(&other));
        return *this;
    }

    UnkGroupAI_ldacd24* operator->() const { return static_cast<UnkGroupAI_ldacd24*>(ptr->target); }
    UnkGroupAI_ldacd24* Get() const { return ptr ? static_cast<UnkGroupAI_ldacd24*>(ptr->target) : nullptr; }
};

struct UnkGroupLife_ldacd24 {
    u8 pad_0x0[0x70];
    s32 state;
};

struct UnkGroupBest_ldacd24 {
    UnkGroupState_ldacd24 state;
    UnkGroupRef_ldacd24 ref;
};

struct UnkMusicPlaying_ldacd24 {
    u8 pad_0x0[0x10];
    u32 kind;
};

struct UnkMusicView_ldacd24 {
    u8 pad_0x0[0x2f8];
    UnkMusicPlaying_ldacd24* playing;
    u8 pad_0x300[0xe20 - 0x300];
    u32 requested_kind;

    u32 PlayingKind() const { return playing ? playing->kind : 0x7fffffff; }
};

// A string id held with the pool it is in.
struct UnkHeldId_ldacd24 {
    StringPoolEntry* data;
    StringPool* pool;

    explicit UnkHeldId_ldacd24(const CStrId& id) : data(id.data), pool(g_string_pool) {
        if (&pool->empty != data)
            ++data->ref_count;
    }
    void Release() {
        if (pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

struct UnkSubAreaIds_ldacd24 {
    u8 pad_0x0[0xb0];
    base::global::CRntVector<CStrId> ids;

    bool Has(const StringPoolEntry* id) const {
        bool found = false;
        for (const CStrId *it = ids.data, *end = it + ids.count; it != end; ++it) {
            const bool match = it->data == id;
            found |= match;
            if (match)
                break;
        }
        return found;
    }
};

struct UnkSubAreaView_ldacd24 {
    u8 pad_0x0[0x3f0];
    UnkSubAreaIds_ldacd24* current;
};

struct UnkAreaView_ldacd24 {
    u8 pad_0x0[0x20];
    CStrId id;
};

static inline void SetLevel(UnkSoundMgr* sounds, s32 index, f32 level) {
    fn_71000fbed8(reinterpret_cast<UnkSoundSystemATK*>(&sounds->field_0x8), index, level);
}

static inline UnkMgr_0xf18* MusicManager() {
    UnkMgr_0xf18* manager = g_unk_71726bc560;
    if (!manager) {
        manager = static_cast<UnkMgr_0xf18*>(AllocateObject(0xf18, 0x3f));
        fn_7100fd3804(manager);
        g_unk_71726bc560 = manager;
    }
    return manager;
}

static inline UnkMusicView_ldacd24* MusicView() {
    return reinterpret_cast<UnkMusicView_ldacd24*>(MusicManager());
}

static inline u32 MusicKind() {
    const u32 playing = MusicView()->PlayingKind();
    const u32 requested = MusicView()->requested_kind;
    return requested == 0 ? playing : requested;
}

static inline UnkManager* SubAreaManager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

static inline base::math::CVector3D Position(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline base::math::CVector3D Difference(const base::math::CVector3D& a, const base::math::CVector3D& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

static inline f32 LengthSquared(const base::math::CVector3D& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static inline void SetGroupsFilter(UnkSoundMgr* manager, u32 mask, u32 filter, f32 time) {
    fn_7100108c2c(manager, &mask, filter, time);
}

static inline void StartReverb(UnkSoundMgr* manager, u32 kind, u32 mask, f32 time) {
    fn_7100108b90(reinterpret_cast<char*>(manager), kind, reinterpret_cast<const UnkSoundHandle_b46a1&>(mask), time);
}

static inline void StopReverb(UnkSoundMgr* manager, u32 mask, f32 time) {
    fn_7100108be8(manager, &mask, time);
}

static inline bool IsActive(const UnkActor* actor) {
    const auto* life = static_cast<const UnkGroupLife_ldacd24*>(actor->field_0x1b8);
    return life && life->state != 2;
}

struct UnkEmmyGroup_ldacd24 {
    void** vtable;
    u32 count;                            // 0x8
    u8 storage[2 * sizeof(WeakHandle*)];  // 0xc
    u8 pad_0x1c[0x4];
    base::snd::SoundHandle sound_0x20;
    base::snd::SoundHandle sound_0x30;
    s32 nearest_slot;                  // 0x40
    u8 chased;                         // 0x44: 1 while a chase lasts
    bool walking;                      // 0x45
    bool outside;                      // 0x46

    UnkGroupRef_ldacd24* begin() { return reinterpret_cast<UnkGroupRef_ldacd24*>(storage); }
    UnkGroupRef_ldacd24* end() { return begin() + count; }

    void FindBest(UnkGroupBest_ldacd24& best) {
        for (UnkGroupRef_ldacd24& ref : *this) {
            if (fn_710024fbc8(ref.Get())) {
                if (best.state.Raise(ref->state))
                    best.ref = ref;
            }
        }
    }

    bool AnyActive() {
        for (UnkGroupRef_ldacd24& ref : *this) {
            if (IsActive(ref->owner))
                return true;
        }
        return false;
    }

    bool AllBarriersUp() {
        for (UnkGroupRef_ldacd24& ref : *this) {
            if (ref->barrier != 1)
                return false;
        }
        return true;
    }

    // The state the music follows: while a barrier is down, a chase lasts once it has begun.
    s32 ResolveState(s32 state) {
        if (AllBarriersUp())
            return state;
        if ((state == 2) | (chased != 0)) {
            chased = 1;
            return 2;
        }
        return state == 1 ? 0 : state;
    }

    s32 NearestSlot() {
        s32 slot = -1;
        f32 nearest = 3.40282347e+38f;
        for (UnkGroupRef_ldacd24& ref : *this) {
            const f32 distance = fn_71005592ac(reinterpret_cast<UnkRangeAI_b0193*>(ref.Get()));
            if (distance > 0.0f && nearest > distance) {
                nearest = distance;
                slot = ref->state.slot;
            }
        }
        return slot;
    }

    bool UpdateMember(const UnkGroupRef_ldacd24& member, s32 slot) {
        UnkGroupRef_ldacd24 hold(member);
        const bool playing =
            fn_71005593f0(reinterpret_cast<UnkEmmyStateAI_b0193*>(hold.Get()), true, nearest_slot, walking);
        fn_7100559f64(reinterpret_cast<UnkEmmyAI_l559f64*>(hold.Get()), false, slot);
        return playing;
    }
};

void fn_7100dacd24(UnkEmmyGroup_ldacd24* self) {
    UnkGroupBest_ldacd24 best;
    self->FindBest(best);

    const u32 current_kind = MusicKind();
    f32 first_level;
    f32 second_level;
    f32 fade = 0.5f;
    u32 kind = current_kind;
    if (fn_7100df5740(g_unk_7101d47310)) {
        if (UnkGroupAI_ldacd24* ai = best.ref.Get()) {
            if (fn_71005436e8(reinterpret_cast<UnkEmmyAIComponent_b46a1*>(ai))) {
                kind = 7;
            } else {
                const UnkGroupAI_ldacd24* strongest = best.ref.operator->();
                if (strongest->barrier && strongest->field_0x29eec == 1)
                    kind = best.state.state == 1 ? 5 : 4;
                else
                    kind = best.state.state == 1 ? 3 : 2;
            }
        }
        first_level = 0.3f;
        second_level = 0.2f;
    } else {
        second_level = 0.0f;
        if (self->AnyActive()) {
            switch (self->ResolveState(best.state.state)) {
            case 2: {
                UnkGroupAI_ldacd24* ai = best.ref.Get();
                if (ai && fn_710024fbc8(ai)) {
                    kind = 7;
                    fade = 0.0f;
                }
                break;
            }
            case 1: {
                const UnkGroupAI_ldacd24* ai = best.ref.Get();
                if (ai && ai->barrier && ai->field_0x29eec == 1)
                    kind = 5;
                else
                    kind = 3;
                break;
            }
            case 0: {
                const UnkGroupAI_ldacd24* ai = best.ref.Get();
                if (ai && ai->barrier && ai->field_0x29eec == 1)
                    kind = 4;
                else
                    kind = 2;
                break;
            }
            }
            first_level = 0.3f;
        } else {
            kind = 6;
            first_level = 0.0f;
        }
    }

    const auto& input =
        reinterpret_cast<const CInputComponent::CTunableInputComponent&>(g_tunable_input_component);
    auto* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310));
    bool walking = false;
    if (player) {
        if (fn_7100df5740(g_unk_7101d47310)) {
            fn_7100d7c5d0(player, UnkMask(0x200), input.fWalkSamusMovementVolume);
            walking = !(player->field_0x260 && fn_710113d83c(player->field_0x260));
        } else {
            fn_7100d7c5d0(player, UnkMask(0x200), 1.0f);
        }
    }

    const f32 music_volume = walking ? input.fWalkMusicVolume : input.fNoWalkMusicVolume;
    if (kind != current_kind) {
        static CStrId s_barrier("emmy_barrier", true);
        static CStrId s_no_barrier("emmy_no_barrier", true);
        if (player && IsActive(player)) {
            const CStrId& id = g_unk_7101d47310->field_0x2238;
            if (id.data != &g_string_pool->empty && (id == s_barrier || id == s_no_barrier))
                fn_7100fdb9e0(MusicManager(), kind, false, -1.0f, fade);
        }
    }
    SetLevel(g_unk_7101d4d820, 1, music_volume * fn_7100fd7b3c(MusicManager()));

    const auto& emmy =
        reinterpret_cast<const CEmmyAIComponent::CTunableEmmyAIComponent&>(g_tunable_emmy_ai_component);
    if (emmy.bEmmyOutsideRoomLowPassActive) {
        UnkGroupAI_ldacd24* ai = best.ref.Get();
        if (ai && ai->owner) {
            // Filters the sound group while the E.M.M.I. is in another sub-area than the current one.
            const UnkActor* owner = ai->owner;
            UnkManager* manager = SubAreaManager();
            const UnkHeading2D point(Position(owner));
            const auto* area = reinterpret_cast<const UnkAreaView_ldacd24*>(
                fn_7100ee29a0(reinterpret_cast<UnkSubAreaMgr_lee29a0*>(manager), &point, 4, nullptr));
            if (area) {
                UnkHeldId_ldacd24 id(area->id);
                if (const UnkSubAreaIds_ldacd24* current =
                        reinterpret_cast<UnkSubAreaView_ldacd24*>(manager)->current) {
                    const bool outside = !current->Has(id.data);
                    const s32 level = fn_7100108c24(g_unk_7101d4d820, 6);
                    const s32 filter = emmy.eEmmyOutsideRoomLowPassFilter;
                    if (self->outside != outside || (self->outside && level != filter)) {
                        self->outside = outside;
                        if (!outside)
                            SetGroupsFilter(g_unk_7101d4d820, 0x40, 0, 0.2f);
                        else
                            SetGroupsFilter(g_unk_7101d4d820, 0x40, filter, 0.2f);
                    }
                    id.pool = g_string_pool;
                }
                id.Release();
            }
        }
    }

    const bool reverb = input.bWalkEmmySoundReverb && walking;
    if (self->walking != reverb) {
        self->walking = reverb;
        if (reverb)
            StartReverb(g_unk_7101d4d820, 4, 0x41, 0.0f);
        else
            StopReverb(g_unk_7101d4d820, 0x41, 0.0f);
    }

    // Whether one of them stands within its range of the player.
    u8 near = 0;
    if (walking) {
        for (UnkGroupRef_ldacd24& ref : *self) {
            UnkGroupAI_ldacd24* ai = ref.Get();
            if (!near && ai->field_0x14c35) {
                const f32 distance_squared = LengthSquared(Difference(Position(ai->owner), Position(player)));
                const f32 range = fn_710054bc28(reinterpret_cast<UnkEmmyAI2_b62a3*>(ai));
                near = distance_squared <= range * range;
            }
        }
    }
    if (!near)
        first_level = 0.0f;
    fn_7100dadb30(UnkNoArg(), first_level, &g_unk_71727bc7b8[0], &self->sound_0x30);
    fn_7100dadb30(UnkNoArg(), second_level, &g_unk_71727bc7b8[1], &self->sound_0x20);

    const s32 slot = self->NearestSlot();
    if (self->count != 0) {
        bool playing = false;
        for (UnkGroupRef_ldacd24& ref : *self)
            playing |= self->UpdateMember(ref, slot);
        if (!playing)
            self->nearest_slot = slot;
    }
}

// CKraidAIComponent unit: Kraid's per-frame belly-bomb and belly-damage step. Counts down the bomb timers
// (dropping each one that runs out), reacts to the bombs now in the world, and while in the belly-damage track
// sends the target a damage request each time the damage timer runs out. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBombMovement.h"
#include "game/CCharClassAttackComponent.h"
#include "game/CInputComponent.h"
#include "game/CKraidAIComponent.h"
#include "game/CPlayerLifeComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkFlagListS7.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineCalls.h"
#include "game/animtree/CLayerNode.h"
#include "reflected/CCharClassIgnoreKraidBellyBombAnimationTrack.h"
#include "reflected/CCharClassKraidBellyDamageTrack.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::ReflectedObject;
using base::reflection::UnkTunable;

struct UnkInputComponent;
struct UnkRequest;
struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;

extern __attribute__((visibility("hidden"))) u64 g_unk_71726f3798;  // the layer node's key
extern CStrId g_unk_71726f3790 __attribute__((visibility("hidden")));
extern u64 g_unk_710164a220;  // the timeline id set when a bomb timer runs out
extern u64 g_unk_710164a228;  // the timeline id set when bombs appear
extern UnkTunable g_unk_7172753ad0;

struct UnkFanBombEntry_ovb0122 {
    u8 pad_0x0[0x10];
    ReflectedObject* movement;  // 0x10
};

struct UnkFanBombList_ovb0122 {
    UnkFanBombEntry_ovb0122** data;
    u32 count;
};

// What a bomb's movement points at (+0x18).
struct UnkKraidBombOwner_l5fdb80 {
    void** vtable;

    // vtable slot 0xe0, called for each bomb.
    void vf_0xe0() { reinterpret_cast<void (*)(UnkKraidBombOwner_l5fdb80*)>(vtable[0xe0 / 8])(this); }
};

struct UnkKraidBombMovement_l5fdb80 {
    u8 pad_0x0[0x18];
    UnkKraidBombOwner_l5fdb80* owner;  // 0x18
};

struct UnkKraidNodeMap_l5fdb80 {
    u8 pad_0x0[0x78];
    ReflectedObject** values;  // 0x78
    u64* keys;                 // 0x80
    u32 count;                 // 0x88

    ReflectedObject** Find(const u64& key) {
        for (u64 i = 0; i != count; ++i) {
            if (keys[i] == key)
                return &values[i];
        }
        return values + count;
    }
};

struct UnkKraidTree_l5fdb80 {
    u8 pad_0x0[0x40];
    UnkKraidNodeMap_l5fdb80* map;  // 0x40
};

struct UnkKraidDamageRequest_l5fdb80 {
    u8 pad_0x0[0x21];
    bool field_0x21;
    u8 pad_0x22[0x7];
    bool field_0x29;
    u8 pad_0x2a[0x2];
    f32 amount;  // 0x2c
    u8 pad_0x30[0x84];
    u32 flags;       // 0xb4
    u8 id_raw[0x8];  // 0xb8: a CStrId
    u8 pad_0xc0[0x40];

    CStrId& Id() { return *reinterpret_cast<CStrId*>(id_raw); }

    UnkKraidDamageRequest_l5fdb80() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkKraidDamageRequest_l5fdb80() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkKraidDamageRequest_l5fdb80) == 0x100, "request layout");

struct UnkKraidDamageTarget_l5fdb80 {
    void** vtable;

    // vtable slot 0x188: takes the damage.
    void vf_0x188(UnkKraidDamageRequest_l5fdb80* request) {
        reinterpret_cast<void (*)(UnkKraidDamageTarget_l5fdb80*, UnkKraidDamageRequest_l5fdb80*)>(
            vtable[0x188 / 8])(this, request);
    }
};

// The parts of an actor this function reads that UnkActor leaves as padding.
struct UnkKraidActor_l5fdb80 {
    u8 pad_0x0[0x30];
    u8 key[0x8];  // 0x30
    u8 pad_0x38[0x1c0 - 0x38];
    UnkKraidDamageTarget_l5fdb80* damage;  // 0x1c0
};

struct UnkKraidPlayer_l5fdb80 {
    u8 pad_0x0[0x1d8];
    UnkInputComponent* input;  // 0x1d8
};

struct UnkKraidTuning_l5fdb80 {
    u8 pad_0x0[0x54c];
    f32 damageInterval;  // 0x54c
};

struct UnkKraidBombTunable_l5fdb80 {
    u8 pad_0x0[0x24];
    f32 bombTime;  // 0x24
};

struct UnkKraidDamageTunable_l5fdb80 {
    u8 pad_0x0[0x294];
    f32 damage;  // 0x294
};

// The time left on one bomb in Kraid's belly.
struct UnkKraidBombTimer_l5fdb80 {
    f32 time;

    explicit UnkKraidBombTimer_l5fdb80(f32 t) : time(t) {}
    UnkKraidBombTimer_l5fdb80(const UnkKraidBombTimer_l5fdb80& o) : time(o.time) {}
};

struct UnkKraidAI_l5fdb80 {
    u8 pad_0x0[0x30];
    UnkActor* actor;  // 0x30
    u8 pad_0x38[0x149e4 - 0x38];
    struct Belly {
        u32 bombsLeft;                                                       // 0x0
        CRntVector<UnkKraidBombTimer_l5fdb80> bombs __attribute__((packed));  // 0x4
        f32 damageTimer;                                                     // 0x2c
        u8 pad_0x30[0x4c - 0x30];
        UnkKraidTuning_l5fdb80* tuning __attribute__((packed));  // 0x4c
    } belly;                                                     // 0x149e4
};
static_assert(__builtin_offsetof(UnkKraidAI_l5fdb80, belly) == 0x149e4, "layout");
static_assert(__builtin_offsetof(UnkKraidAI_l5fdb80::Belly, tuning) == 0x4c, "layout");

// Drops the timer at `it`, moving the later ones down, and returns where the next one now is.
static inline UnkKraidBombTimer_l5fdb80* Erase(CRntVector<UnkKraidBombTimer_l5fdb80>& timers,
                                               UnkKraidBombTimer_l5fdb80* it) {
    u32 index = it - timers.data;
    if (index < timers.count) {
        for (u32 i = index;i < timers.count - 1; ++i) {
            UnkKraidBombTimer_l5fdb80* cur = &timers.data[i];
            new (cur) UnkKraidBombTimer_l5fdb80(cur[1]);
        }
        timers.count = timers.count - 1;
    }
    return timers.data + index;
}

// The layer node under g_unk_71726f3798 in the tree, when it is a CLayerNode.
static inline UnkLayerNode* FindLayer(UnkKraidTree_l5fdb80* tree) {
    UnkKraidNodeMap_l5fdb80* map = tree->map;
    ReflectedObject** it = map->Find(g_unk_71726f3798);
    ReflectedObject* layer = nullptr;
    if (it != map->values + map->count) {
        if (ReflectedObject* node = *it)
            layer = fn_710009d50c(node->refl_GetDynamicClass(), fn_71002e43a4()) ? node : nullptr;
    }
    return reinterpret_cast<UnkLayerNode*>(layer);
}

// Sets `id` on a timeline, on all layers.
static inline void SetTimeline(void* timeline, const u64* id) {
    base::global::timeline::TLayers layers = base::global::timeline::AllLayers();
    fn_7100a2cb7c(static_cast<UnkTimelineComponent*>(timeline), id, &layers.bits, false, -1.0f);
}

// Sets `id` on the actor's timeline and on its target's, when that has one.
static inline void SetTimelines(UnkKraidAI_l5fdb80* self, const u64* id) {
    SetTimeline(self->actor->field_0x2e8, id);
    if (fn_7100d7c990(self->actor)->field_0x2e8)
        SetTimeline(fn_7100d7c990(self->actor)->field_0x2e8, id);
}

void fn_71005fdb80(UnkKraidAI_l5fdb80* self, f32 dt) {
    void* target_tree = fn_7100d7c990(self->actor)->field_0x220;
    void* tree = self->actor->field_0x220;
    UnkFanBombList_ovb0122* list = fn_7100aa9ecc();
    if (!tree)
        return;
    UnkAnimationComponent* anim = static_cast<UnkAnimationComponent*>(tree);
    UnkKraidAI_l5fdb80::Belly& belly = self->belly;
    u32 new_bombs = list->count;

    if (belly.bombs.count != 0) {
        UnkKraidBombTimer_l5fdb80* it = belly.bombs.data;
        while (belly.bombs.end() != it) {
            it->time -= dt;
            if (it->time < 0.0f && !fn_710117b348(anim, CCharClassIgnoreKraidBellyBombAnimationTrack::refl_GetClass())) {
                it = Erase(belly.bombs, it);
                SetTimelines(self, &g_unk_710164a220);
                fn_71002e465c(FindLayer(static_cast<UnkKraidTree_l5fdb80*>(tree)), 1.0f);
                UnkSendAction(tree, 0xf34062645faece9d, 0xb2a7539239c3aad5, 2,
                              base::global::timeline::AllLayers().bits);
            } else {
                ++it;
            }
        }
        if (belly.bombsLeft == 0 && belly.bombs.count == 0) {
            UnkSendAction(target_tree, 0xec9227e3237518ff, 0xf4061ff25a2163d6, 2,
                          base::global::timeline::AllLayers().bits);
            UnkSendAction(tree, 0xec9227e3237518ff, 0xf4061ff25a2163d6, 2,
                          base::global::timeline::AllLayers().bits);
        }
    }

    if (new_bombs != 0) {
        for (UnkFanBombEntry_ovb0122 **p = list->data, **e = p + list->count; p != e; ++p)
            reinterpret_cast<UnkKraidBombMovement_l5fdb80*>((*p)->movement)->owner->vf_0xe0();
        u32 left = belly.bombsLeft;
        belly.bombsLeft = left < new_bombs ? 0 : left - new_bombs;
        belly.bombs.EmplaceBack(
            UnkKraidBombTimer_l5fdb80(reinterpret_cast<UnkKraidBombTunable_l5fdb80*>(&g_unk_7172753ad0)->bombTime));
        SetTimelines(self, &g_unk_710164a228);
        if (belly.bombsLeft == 0) {
            UnkKraidPlayer_l5fdb80* player =
                reinterpret_cast<UnkKraidPlayer_l5fdb80*>(fn_7100dec788(g_unk_7101d47310));
            if (player && player->input)
                fn_7100872460(player->input, true, false, &g_unk_71726f37a0);
        }
    }

    if (!fn_710117b348(anim, CCharClassKraidBellyDamageTrack::refl_GetClass()))
        return;
    if (belly.damageTimer > 0.0f) {
        belly.damageTimer -= dt;
        if (belly.damageTimer < 0.0f)
            belly.damageTimer = 0.0f;
    }
    if (belly.damageTimer != 0.0f)
        return;
    belly.damageTimer = belly.tuning->damageInterval;
    UnkKraidDamageRequest_l5fdb80 request;
    request.Id() = g_unk_71726f3790;
    fn_71008c1538(reinterpret_cast<UnkRequest*>(&request),
                  reinterpret_cast<UnkKraidDamageTunable_l5fdb80*>(&g_unk_7172716160)->damage);
    request.flags = 0x10000000;
    request.field_0x21 = true;
    request.field_0x29 = true;
    request.amount = belly.damageTimer;
    reinterpret_cast<UnkKraidActor_l5fdb80*>(fn_7100d7c990(self->actor))->damage->vf_0x188(&request);
    fn_710116a168(reinterpret_cast<UnkKraidActor_l5fdb80*>(fn_7100d7c990(self->actor))->damage,
                  reinterpret_cast<UnkKraidActor_l5fdb80*>(self->actor)->key);
}

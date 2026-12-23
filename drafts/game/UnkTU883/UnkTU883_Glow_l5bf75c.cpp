// CHydrogigaAIComponent's unit (tools/tu_map.py unit 883): counts down the timer of the part a hit landed on and,
// while it runs, makes the part glow through the owner's material table; when it runs out the part is reset.
// Names and layouts are placeholders.
#include "base/color/CColor4F.h"
#include "base/global/CRntSmallDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CFXComponent.h"
#include "game/CMaterialFXComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2553.h"
#include "types.h"

using base::global::CStrId;

struct UnkHydrogigaAIReset_b63a3;
struct UnkHydrogigaEntry_b63a3;
void fn_71005c11fc(UnkHydrogigaAIReset_b63a3* self, UnkHydrogigaEntry_b63a3* entry, bool on);

// The key fn_7100926874 takes: a part's name.
struct UnkMaterialKey_l5bf75c {
    u64 field_0x0;
    CStrId name;
    u32 field_0x10;
    u32 field_0x14;
    explicit UnkMaterialKey_l5bf75c(const CStrId& name) : field_0x0(0), name(name), field_0x10(0), field_0x14(0) {}
    const UnkKey& AsKey() const { return reinterpret_cast<const UnkKey&>(*this); }
};

// A part's timer and name.
struct UnkHydrogigaTimer_l5bf75c {
    f32 time;
    u8 pad_0x4[0x44];
    CStrId name;  // +0x48
    u8 pad_0x50[8];
};
static_assert(sizeof(UnkHydrogigaTimer_l5bf75c) == 0x58, "layout");

using UnkHydrogigaTimers_l5bf75c = base::global::CRntSmallDictionary<CStrId, UnkHydrogigaTimer_l5bf75c>;

// The collider a hit landed on: its group name at +0x20.
struct UnkHydrogigaHitCollider_l5bf3cc {
    u8 pad_0x0[0x20];
    CStrId group;
};

struct UnkHydrogigaHit_l5bf3cc {
    u8 pad_0x0[0x60];
    UnkHydrogigaHitCollider_l5bf3cc* collider;  // +0x60
    u8 pad_0x68[0x4c];
    u32 flags;  // +0xb4
    u8 pad_0xb8[0x40];
    f32 damage;  // +0xf8
};

struct UnkHydrogigaCharClass_l5bf3cc {
    u8 pad_0x0[0x564];
    bool clear_on_hit;  // +0x564
};

struct UnkHydrogigaOwner_l5bf3cc {
    u8 pad_0x0[0x280];
    UnkWorld* world;              // +0x280
    UnkTable_926874* materials;  // +0x288
};

struct UnkHydrogigaAI_l5bf3cc {
    u8 pad_0x0[0x30];
    UnkHydrogigaOwner_l5bf3cc* owner;  // +0x30
    u8 pad_0x38[0x149a0 - 0x38];
    UnkHydrogigaCharClass_l5bf3cc* char_class;  // +0x149a0
    u8 pad_0x149a8[0x38];
    UnkHydrogigaTimers_l5bf75c timers;  // +0x149e0
};
static_assert(__builtin_offsetof(UnkHydrogigaAI_l5bf3cc, timers) == 0x149e0, "layout");

// The timer under key: the first match, or the end.
static inline UnkHydrogigaTimer_l5bf75c& At(UnkHydrogigaTimers_l5bf75c& timers, const CStrId& key) {
    u64 i = 0;
    for (; i != timers.count; ++i)
        if (timers.keys[i] == key)
            break;
    return timers.values[i];
}

bool fn_71005bf75c(UnkHydrogigaAI_l5bf3cc* self, UnkHydrogigaHit_l5bf3cc* hit) {
    UnkHydrogigaHitCollider_l5bf3cc* collider = hit->collider;
    if (self->timers.Find(collider->group) == self->timers.End())
        return false;
    UnkHydrogigaTimer_l5bf75c& timer = At(self->timers, collider->group);
    s32 result;
    if (timer.time > 0.0f) {
        if (fn_7100dffc58(g_unk_7101d47310) == 3)
            fn_71008c1538(reinterpret_cast<UnkRequest*>(hit), timer.time);

        if (hit->flags & 0x40800) {
            if (self->char_class->clear_on_hit) {
                timer.time = 0.0f;
                result = 1;
            } else {
                result = 0;
            }
        } else {
            result = 1;
            f32 time = timer.time - hit->damage;
            timer.time = !(time < 0.0f) ? time : 0.0f;
        }

        if (timer.time <= 0.0f) {
            fn_71005c11fc(reinterpret_cast<UnkHydrogigaAIReset_b63a3*>(self),
                          reinterpret_cast<UnkHydrogigaEntry_b63a3*>(&timer), true);
        } else {
            base::color::CColor4F inner(0.01f, 1.0f, 0.01f, 1.0f);
            base::color::CColor4F outer(0.001f, 0.5f, 0.5f, 0.1f);
            UnkHydrogigaOwner_l5bf3cc* owner = self->owner;
            UnkTable_926874* materials = owner->materials;
            if (materials) {
                UnkWorld* world = owner->world;
                if (world && fn_7101152b90(world, timer.name.data->Key())) {
                    {
                        CStrId name = timer.name;
                        fn_7100926874(materials, UnkMaterialKey_l5bf75c(name).AsKey(), 0,
                                      base::math::CVector4D{5.0f, 5.0f, 5.0f, 1.0f}, fn_7100030878(&inner), 1, 1,
                                      0.1f);
                    }
                    {
                        CStrId name = timer.name;
                        fn_7100926874(materials, UnkMaterialKey_l5bf75c(name).AsKey(), 1,
                                      base::math::CVector4D{5.0f, 5.0f, 5.0f, 1.0f}, fn_7100030878(&outer), 1, 1,
                                      0.1f);
                    }
                }
            }
        }
    } else {
        result = 0;
    }
    return result;
}

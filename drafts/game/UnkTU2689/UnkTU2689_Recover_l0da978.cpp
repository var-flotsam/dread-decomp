// UnkTU2689 (CPlayerMovement's unit): fn_71010da978, the per-frame step of a timed recovery: while it runs,
// the progress advances (faster once no interrupting entry was queued for a while), ending it when full, and a
// periodic damage request is sent to the owner's life component. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CGrabComponent.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2689.h"
#include "game/UnkTimelineCalls.h"
#include "types.h"

char* fn_710116a168(char* p0, char* p1);
extern const u64 g_unk_710164cf18;  // reached through the GOT
extern base::global::CStrId g_unk_7172a03e30 __attribute__((visibility("hidden")));

struct UnkRecoverTunable_l0da978 {
    u8 pad_0x0[0x64];
    f32 damage_interval;  // 0x64
};

// The damage request (0x100 bytes, game/DamageRequest.h), built and destroyed by its unit's functions.
struct UnkDamageRequest_l0da978 {
    u8 pad_0x0[0x21];
    bool field_0x21;
    u8 pad_0x22[0x7];
    bool field_0x29;
    u8 pad_0x2a[0x2];
    f32 field_0x2c;
    u8 pad_0x30[0x84];
    u32 field_0xb4;
    u8 damage_id_raw[0x8];  // 0xb8: a CStrId, released by the request's destructor
    u8 pad_0xc0[0x40];

    base::global::CStrId& DamageId() { return *reinterpret_cast<base::global::CStrId*>(damage_id_raw); }
    UnkDamageRequest_l0da978() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkDamageRequest_l0da978() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};
static_assert(sizeof(UnkDamageRequest_l0da978) == 0x100, "UnkDamageRequest_l0da978 size");

struct UnkLifeTarget_l0da978 {
    void** vtable;

    void vf_0x188(UnkDamageRequest_l0da978* request) {
        reinterpret_cast<void (*)(UnkLifeTarget_l0da978*, UnkDamageRequest_l0da978*)>(vtable[0x188 / 8])(this,
                                                                                                    request);
    }
};

struct UnkRecoverOwner_l0da978 {
    u8 pad_0x0[0x30];
    char field_0x30[0x190];
    UnkLifeTarget_l0da978* life;  // 0x1c0
    u8 pad_0x1c8[0x98];
    void* grab;  // 0x260
    u8 pad_0x268[0x80];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkRecoverAnimInner_l0da978 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkRecoverAnim_l0da978 {
    u8 pad_0x0[0x80];
    UnkRecoverAnimInner_l0da978* inner;  // 0x80
};

struct UnkRecoverEntry_l0da978 {
    s32 kind;
    u8 pad_0x4[0x10];
};

struct UnkRecover_l0da978 {
    u8 pad_0x0[0x30];
    UnkRecoverOwner_l0da978* owner;  // 0x30
    u8 pad_0x38[0x370];
    bool field_0x3a8;
    u8 pad_0x3a9[0x417];
    UnkRecoverAnim_l0da978* anim;  // 0x7c0
    u8 pad_0x7c8[0x10e8];
    bool active;          // 0x18b0
    f32 progress;         // 0x18b4
    f32 elapsed;          // 0x18b8
    f32 duration;         // 0x18bc
    f32 field_0x18c0;
    f32 damage_timer;     // 0x18c4
    f32 damage;           // 0x18c8
    f32 quiet_time;       // 0x18cc
    bool field_0x18d0;
    u8 pad_0x18d1[0x3f];
    UnkRecoverEntry_l0da978 entries[120];  // 0x1910
    s32 entry_count;                       // 0x2270
};
static_assert(__builtin_offsetof(UnkRecover_l0da978, anim) == 0x7c0, "UnkRecover_l0da978 layout");
static_assert(__builtin_offsetof(UnkRecover_l0da978, active) == 0x18b0, "UnkRecover_l0da978 layout");
static_assert(__builtin_offsetof(UnkRecover_l0da978, entries) == 0x1910, "UnkRecover_l0da978 layout");
static_assert(__builtin_offsetof(UnkRecover_l0da978, entry_count) == 0x2270, "UnkRecover_l0da978 layout");

// Entry kinds that do not interrupt the recovery.
inline bool IsQuietKind(s32 kind) {
    switch (kind) {
    case 0:
    case 0x4:
    case 0x8:
    case 0x10:
    case 0x20:
    case 0x40:
    case 0x80:
    case 0x80000:
    case 0x4000000:
    case 0x8000000:
        return true;
    default:
        return false;
    }
}

void fn_71010da978(UnkRecover_l0da978* self, f32 dt) {
    UnkPlayerMovementD_b0204* movement = reinterpret_cast<UnkPlayerMovementD_b0204*>(self);
    if (!self->active) {
        self->elapsed += dt;
    } else if (self->owner->grab && fn_710113d83c(self->owner->grab)) {
        fn_71010d7d0c(movement, 2);
    }
    if (!self->active)
        return;

    if (self->field_0x3a8 || self->field_0x18d0) {
        if (self->progress == 0.0f) {
            UnkTimelineComponent* timeline = self->owner->timeline;
            if (self->field_0x3a8 && timeline) {
                u64 id = self->anim->inner->id;
                alignas(8) u32 mask = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &id, &mask, false, -1.0f);
            }
        }

        self->quiet_time += dt;
        bool interrupted = false;
        for (s32 i = 0; i != self->entry_count; i++) {
            if (!IsQuietKind(self->entries[i].kind)) {
                interrupted = true;
                break;
            }
        }
        if (interrupted) {
            self->quiet_time = 0.0f;
            if (UnkTimelineComponent* timeline = self->owner->timeline) {
                u32 mask = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &g_unk_710164cf18, &mask, false, -1.0f);
            }
        }
        self->entry_count = 0;

        if (self->quiet_time > 0.1f)
            self->progress += dt;
        else
            self->progress += self->duration * dt / self->field_0x18c0;
        if (self->progress >= self->duration)
            fn_71010d7d0c(movement, 0);
    }

    if (self->damage > 0.0f) {
        if (self->damage_timer == 0.0f) {
            self->damage_timer =
                reinterpret_cast<const UnkRecoverTunable_l0da978*>(&g_unk_7172a03d80)->damage_interval;
            UnkDamageRequest_l0da978 request;
            request.DamageId() = g_unk_7172a03e30;
            fn_71008c1538(reinterpret_cast<UnkRequest*>(&request), self->damage);
            request.field_0xb4 = 0x10000000;
            request.field_0x21 = true;
            request.field_0x29 = true;
            request.field_0x2c = self->damage_timer;
            self->owner->life->vf_0x188(&request);
            fn_710116a168(reinterpret_cast<char*>(self->owner->life), self->owner->field_0x30);
        } else {
            self->damage_timer -= dt;
            if (self->damage_timer < 0.0f)
                self->damage_timer = 0.0f;
        }
    }
}

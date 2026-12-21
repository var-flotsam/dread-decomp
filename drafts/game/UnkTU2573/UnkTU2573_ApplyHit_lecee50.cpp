// Unit 2573 (no reliable name): applies an attack to a hit actor. It builds the damage request, asks the actor's
// life component and its second handler to take the hit, and when nothing blocked it stores the hit's data in
// the attack and keeps weak references to both parties. Names and layouts are placeholders.
#include "base/math/UnkZeroVector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CShotManager/CTunableShotManager.h"
#include "game/UnkTU1370.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkAttackData_b0258e;
struct UnkDamageReq_b0258e;
struct UnkDamageActor_b0258e;

void fn_7100ecdcb0(UnkAttackData_b0258e* a, UnkDamageReq_b0258e* req, UnkDamageActor_b0258e* actor, const u32* pos,
                   const u32* dir, f32 value);

struct UnkStruct_71008c0c74;
struct UnkBase_71003cc474;

struct UnkHitReq_ecee50 {
    u8 pad_0x0[0xb5];
    u8 field_0xb5;
    u8 pad_0xb6[0x4a];

    UnkHitReq_ecee50() { fn_71008c0c74(reinterpret_cast<UnkStruct_71008c0c74*>(this)); }
    ~UnkHitReq_ecee50() { fn_71008c1558(reinterpret_cast<UnkBase_71003cc474*>(this)); }
};

struct UnkHitLink_ecee50 {
    u8 pad_0x0[0x10];
    UnkWeakTarget* target;  // 0x10
};

struct UnkHitInfo_ecee50 {
    u8 pad_0x0[0x14];
    u32 field_0x14;
    u32 field_0x18;
    u32 field_0x1c;
    u8 pad_0x20[0xc];
    u32 field_0x2c;
    u32 field_0x30;
    u32 field_0x34;
    u8 pad_0x38[4];
    u8 flags;  // 0x3c
};

struct UnkHitAttack_ecee50 {
    u8 pad_0x0[0x28];
    WeakHandle* field_0x28;
    WeakHandle* field_0x30;
    u32 words[12];  // 0x38
    u8 pad_0x68[0x50];
    u32 pos[3];  // 0xb8
};

struct UnkHitHandler_ecee50 {
    virtual void vf_0x0();
};

struct UnkHitLife_ecee50 {
    s32 Hit(void* a, void* req, UnkHitInfo_ecee50* info) {
        return reinterpret_cast<s32 (*)(UnkHitLife_ecee50*, void*, void*, UnkHitInfo_ecee50*)>(
            (*reinterpret_cast<void***>(this))[0x190 / 8])(this, a, req, info);
    }
};

struct UnkHitSecond_ecee50 {
    s32 Hit(void* a, void* req, UnkHitInfo_ecee50* info) {
        return reinterpret_cast<s32 (*)(UnkHitSecond_ecee50*, void*, void*, UnkHitInfo_ecee50*)>(
            (*reinterpret_cast<void***>(this))[0x168 / 8])(this, a, req, info);
    }
};

struct UnkHitActor_ecee50 {
    u8 pad_0x0[0x1b8];
    UnkHitLife_ecee50* life;  // 0x1b8
};

UnkHitSecond_ecee50* fn_710031cbd4(UnkHitActor_ecee50* actor);
bool fn_7100ecf1ec(UnkHitAttack_ecee50* self, UnkHitActor_ecee50* actor, UnkHitInfo_ecee50* info);
void fn_7100ece124(UnkHitAttack_ecee50* self, UnkHitActor_ecee50* actor, void* a, void* b, UnkHitInfo_ecee50* info,
                   s32* result);

s32 fn_7100ecee50(UnkHitAttack_ecee50* self, UnkHitActor_ecee50* actor, void* a, void* b, UnkHitInfo_ecee50* info,
                  UnkWeakTarget* other) {
    s32 stored = 0;
    s32 result = 0;
    UnkHitReq_ecee50 req;
    fn_7100ecdcb0(reinterpret_cast<UnkAttackData_b0258e*>(self), reinterpret_cast<UnkDamageReq_b0258e*>(&req),
                  reinterpret_cast<UnkDamageActor_b0258e*>(actor), reinterpret_cast<const u32*>(&g_unk_710164779c),
                  reinterpret_cast<const u32*>(&g_unk_710164779c), 0.0f);
    if (!fn_7100ed77a0(g_unk_71726af0b0)) {
        bool handled = false;
        if (actor) {
            if (UnkHitLife_ecee50* life = actor->life) {
                result = stored = life->Hit(nullptr, &req, info);
                handled = true;
            }
            if (UnkHitSecond_ecee50* second = fn_710031cbd4(actor)) {
                result = stored = second->Hit(nullptr, &req, info);
                handled = true;
            }
        }
        if (!handled && (req.field_0xb5 & 0x10))
            result = stored = 1;
    }
    if (fn_7100ecf1ec(self, actor, info)) {
        if (result == 0)
            result = stored = 2;
    } else if (result != 2) {
        u32 x = info->field_0x14, y = info->field_0x18, z = info->field_0x1c;
        u32 px = self->pos[0], py = self->pos[1], pz = self->pos[2];
        u32 ux, uy, uz;
        if (info->flags & 0x10) {
            ux = info->field_0x2c;
            uy = info->field_0x30;
            uz = info->field_0x34;
        } else {
            ux = px ^ 0x80000000;
            uy = py ^ 0x80000000;
            uz = pz ^ 0x80000000;
        }
        self->words[0] = 0xffffffff;
        self->words[1] = x;
        self->words[2] = y;
        self->words[3] = z;
        self->words[4] = px;
        self->words[5] = py;
        self->words[6] = pz;
        self->words[7] = ux;
        self->words[8] = uy;
        self->words[9] = uz;
        self->words[10] = 0;
        self->words[11] = 0x38;
        AssignRef(&self->field_0x28, GetWeakHandle(reinterpret_cast<UnkHitLink_ecee50*>(*reinterpret_cast<void**>(info))->target));
        AssignRef(&self->field_0x30, GetWeakHandle(other));
        fn_7100ece124(self, actor, a, b, info, &stored);
        result = stored;
    }
    return result;
}

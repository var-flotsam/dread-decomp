// CAbilityShinespark's unit: when the actor has its shot object (+0x208), either reattaches the object to
// a collider and sends the actor's animation a ground request (flag set), or builds the request for the
// other case; then sends it to the animation track or hands it to the object. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1730.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726b09a8;

struct UnkReqDesc_l329f74 {
    u64 words[2];
};

struct UnkReqBlend_l329f74 {
    u32 a, b, c;
};

struct UnkReqParams_l329f74 {
    s64 id;
    u64 desc[2];
    UnkReqBlend_l329f74 blend;
    u32 flags;
    u32 mask;

    UnkReqParams_l329f74(UnkReqDesc_l329f74 d, UnkReqBlend_l329f74 b, u32 mask_)
        : id(-1), desc{d.words[0], d.words[1]}, blend(b), flags(0), mask(mask_) {}
};

struct UnkReqBase_l329f74 {
    void* vtable;
    UnkReqBase_l329f74() { vtable = g_unk_7101a22cb8 + 2; }
};

struct UnkReqSpeed_l329f74 {
    f32 x;
    f32 y;
};

struct UnkRequest_l329f74 : UnkReqBase_l329f74 {
    UnkReqParams_l329f74 params;
    u32 mode;
    UnkReqSpeed_l329f74 speed;
    u32 field_0x44;

    UnkRequest_l329f74(const UnkReqDesc_l329f74& d, const UnkReqBlend_l329f74& b, void* state_vtable)
        : params(d, b, UnkAll_SpitSend().value) {
        mode = 3;
        speed = UnkReqSpeed_l329f74();
        field_0x44 = 0;
        vtable = state_vtable;
    }
};

struct UnkShotObject_l329f74;
struct UnkShotActor_l329f74;

struct UnkShotSub_l329f74;
struct UnkShotSubVtable_l329f74 {
    void* pad_0x0[0x40];
    bool (*vf_0x200)(UnkShotSub_l329f74* self, const f32* pos, void* a, u32 b, void* c, u32 d);
};
struct UnkShotSub_l329f74 {
    UnkShotSubVtable_l329f74* vtable;
    u8 pad_0x8[0x3c4];
    u32 field_0x3cc;
};

struct UnkShotObjVtable_l329f74 {
    void* pad_0x0[0x56];
    void (*vf_0x2b0)(UnkShotObject_l329f74* self, void* collider);
};

struct UnkShotRecord_l329f74 {
    u8 pad_0x0[0x10];
    s32 kind;
};

struct UnkShotObject_l329f74 {
    UnkShotObjVtable_l329f74* vtable;
    u8 pad_0x8[0xf1];
    bool active;  // 0xf9
    u8 pad_0xfa[0x2c0e];
    UnkShotRecord_l329f74* record;  // 0x2d08
};
static_assert(__builtin_offsetof(UnkShotObject_l329f74, record) == 0x2d08, "layout");

struct UnkShotActorVtable_l329f74 {
    void* pad_0x0[0x1a];
    void (*vf_0xd0)(UnkShotActor_l329f74* self, const f32* pos, bool flag);
};

struct UnkShotActor_l329f74 {
    UnkShotActorVtable_l329f74* vtable;
    u8 pad_0x8[0x3c];
    f32 pos_x;  // 0x44
    u8 pad_0x48[0xc];
    f32 pos_y;  // 0x54
    u8 pad_0x58[0xc];
    f32 pos_z;  // 0x64
    u8 pad_0x68[0x190];
    UnkShotSub_l329f74* sub;  // 0x1f8
    u8 pad_0x200[0x8];
    UnkShotObject_l329f74* shot;  // 0x208
    u8 pad_0x210[0x10];
    UnkStruct_7101176ea8* animation;  // 0x220
    u8 pad_0x228[0x78];
    UnkCollisionContainer* collision;  // 0x2a0
};
static_assert(__builtin_offsetof(UnkShotActor_l329f74, animation) == 0x220, "layout");
static_assert(__builtin_offsetof(UnkShotActor_l329f74, collision) == 0x2a0, "layout");

struct UnkShotLink_l329f74 {
    u8 pad_0x0[0x30];
    UnkShotActor_l329f74* actor;
};

struct UnkShinesparkShot_l329f74 {
    u8 pad_0x0[0xc0];
    UnkShotLink_l329f74* link;
};

// The id table's slot at +0xfe8.
struct UnkIdTableB_l329f74 {
    u8 pad_0x0[0xfe8];
    base::global::CStrId field_0xfe8;
};

void fn_7100329f74(UnkShinesparkShot_l329f74* self) {
    UnkShotActor_l329f74* actor = self->link->actor;
    UnkShotObject_l329f74* shot = actor->shot;
    if (!shot)
        return;

    s32 wantedKind;
    if (shot->active) {
        if (UnkCollisionObject* collider = fn_71008640a4(actor->collision, &g_unk_71726b09a8)) {
            shot->vtable->vf_0x2b0(shot, collider);
            UnkShotActor_l329f74* a = self->link->actor;
            UnkShotSub_l329f74* sub = a->sub;
            f32 x = a->pos_x;
            f32 y = a->pos_y;
            f32 z = a->pos_z;
            f32 pos[3] = {x, y, z};
            UnkShotSubVtable_l329f74* vt = sub->vtable;
            u32 key = sub->field_0x3cc;
            if (vt->vf_0x200(sub, pos, nullptr, key, nullptr, 3))
                self->link->actor->vtable->vf_0xd0(self->link->actor, pos, true);
        }
        UnkRequest_l329f74 request(reinterpret_cast<const UnkReqDesc_l329f74&>(g_unk_710164b958),
                                   reinterpret_cast<const UnkReqBlend_l329f74&>(g_unk_7172769740),
                                   g_unk_7101a22ce8 + 0x10);
        request.params.id = GameManagerIdTable().field_0xfd0.data->Key();
        request.params.flags |= 1;
        wantedKind = 1;
        if (shot->record && shot->record->kind == wantedKind) {
            CAnimationComponent_SendActionRequestRecordToTrack(
                self->link->actor->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request.params),
                0xf4061ff25a2163d6);
            return;
        }
        fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(shot), &request);
    } else {
        UnkRequest_l329f74 request(reinterpret_cast<const UnkReqDesc_l329f74&>(g_unk_710164b958),
                                   reinterpret_cast<const UnkReqBlend_l329f74&>(g_unk_7172769740),
                                   reinterpret_cast<char*>(g_unk_7101a22d18) + 0x10);
        request.params.id =
            reinterpret_cast<UnkIdTableB_l329f74&>(GameManagerIdTable()).field_0xfe8.data->Key();
        request.params.flags |= 1;
        wantedKind = 2;
        if (shot->record && shot->record->kind == wantedKind) {
            CAnimationComponent_SendActionRequestRecordToTrack(
                self->link->actor->animation, reinterpret_cast<const UnkRequest_7101176ea8*>(&request.params),
                0xf4061ff25a2163d6);
            return;
        }
        fn_710031433c(reinterpret_cast<UnkAccessTarget_la70e48*>(shot), &request);
    }
}

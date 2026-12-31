// CHydrogigaAIComponent's unit: at the owner's collider named in the request, spawns an effect from the
// model manager (one of two paths by the request's sign), switches two effect parts off, resets a timeline
// value, optionally hands the collider's position on and sets two model flags.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CCoreXAIComponent.h"
#include "game/CFXComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU134.h"
#include "game/UnkTU2739.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
#include "types.h"

char* fn_71007c36a0(char* p0, char* p1);

// The two effect paths, picked by the sign of the request's side.
extern const u64 g_unk_71726eb468[2] __attribute__((visibility("hidden")));

// The collider as this function calls it: slot 0x70 gives its transform.
struct UnkCollider_l5c11fc {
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
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual const Transform* vf_0x70();
};

struct UnkFxObject_ovb0041;
struct UnkFxVtable_l5c11fc {
    void* unk_0x0[2];
    void (*set_position)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);   // 0x10
    void (*set_rotation)(UnkFxObject_ovb0041* self, const base::math::CVector3D* v);  // 0x18
    void (*set_scale)(UnkFxObject_ovb0041* self, const base::math::Vector3* v);      // 0x20
    void* unk_0x28[13];
    void (*set_loop)(UnkFxObject_ovb0041* self, bool loop);  // 0x90
    void (*set_speed)(UnkFxObject_ovb0041* self, f32 speed);  // 0x98
};
static inline UnkFxVtable_l5c11fc* FxVtable(UnkFxObject_ovb0041* fx) {
    return *reinterpret_cast<UnkFxVtable_l5c11fc**>(fx);
}

// An effect part named by its hash (+0x30).
struct UnkFxPart_l5c11fc {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkRequest_l5c11fc {
    f32 side;
    u8 pad_0x4[0x4];
    base::global::CStrId collider;  // 0x8
    u8 pad_0x10[0x8];
    u64 flag_a;        // 0x18
    u64 flag_b;        // 0x20
    u64 timeline_id;   // 0x28
    u8 pad_0x30[0x18];
    UnkFxPart_l5c11fc* part_b;  // 0x48
    UnkFxPart_l5c11fc* part_a;  // 0x50
};

struct UnkComponent_l5c11fc {
    u8 pad_0x0[0x30];
    UnkActor* owner;
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Sets the timeline's value for `id` to the mask of all timeline layers.
static inline void SetAll(UnkTimelineComponent* timeline, const u64* id) {
    base::reflection::UnkReflTypeIdArg all;
    all.id = base::global::timeline::AllLayers().bits;
    fn_7100a2cb7c(timeline, id, &all.id, false, -1.0f);
}

struct UnkHydrogigaAIReset_b63a3;
struct UnkHydrogigaEntry_b63a3;

void fn_71005c11fc(UnkHydrogigaAIReset_b63a3* component, UnkHydrogigaEntry_b63a3* entry, bool pass_position) {
    UnkComponent_l5c11fc* self = reinterpret_cast<UnkComponent_l5c11fc*>(component);
    UnkRequest_l5c11fc* request = reinterpret_cast<UnkRequest_l5c11fc*>(entry);
    UnkActor* owner = self->owner;
    UnkCollisionContainer* collision = owner->field_0x2a0;
    auto* model = static_cast<UnkFlagTarget*>(owner->field_0x228);
    char* target = fn_71004dad10(owner);
    if (!model || !collision || !target)
        return;

    fn_71008640a4(collision, &request->collider);
    auto* collider = reinterpret_cast<UnkCollider_l5c11fc*>(fn_71008640a4(collision, &request->collider));
    if (!collider)
        return;

    base::math::Vector3 translation = collider->vf_0x70()->GetTranslation();
    fn_7100d35a98(reinterpret_cast<UnkEntry*>(collider), false);

    UnkModelManager* manager = ModelManager();
    const void* path = request->side < 0.0f ? &g_unk_71726eb468[1] : &g_unk_71726eb468[0];
    base::math::Vector3 position = translation;
    base::math::CVector3D rotation = g_unk_710164779c;
    base::math::Vector3 scale(1.0f, 1.0f, 1.0f);
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, false, true);
    if (fx) {
        FxVtable(fx)->set_position(fx, &position);
        FxVtable(fx)->set_rotation(fx, &rotation);
        FxVtable(fx)->set_scale(fx, &scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        FxVtable(fx)->set_loop(fx, true);
        FxVtable(fx)->set_speed(fx, -1.0f);
        fn_71011a9bb4(manager, fx);
    }

    auto* world = static_cast<UnkWorld*>(self->owner->field_0x280);
    fn_710114fe8c(world, request->part_a->hash, 0, 0);
    fn_710114fe8c(world, request->part_b->hash, 0, 0);

    if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8))
        SetAll(timeline, &request->timeline_id);

    if (pass_position)
        fn_71007c36a0(target, reinterpret_cast<char*>(&translation));

    fn_7101172780(model, reinterpret_cast<const char*>(&request->flag_a));
    fn_7101172780(model, reinterpret_cast<const char*>(&request->flag_b));
}

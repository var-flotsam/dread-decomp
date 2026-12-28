// CItemLifeComponent unit (tools/tu_map.py unit 1379): the hit override. Flags the owner's object, listens to
// the owner's animation (+0x220) and sends it an action, or dies at once without one; then the base call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CLifeComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU372.h"
#include "game/UnkTU883.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkItemLife_l8e1ea4;
void fn_71008e1ea4(UnkItemLife_l8e1ea4* self);
struct UnkWaterTriggerChange_la68480;
u32 fn_71008e2a74(char* p0, char* p1);

// What the owner's object is given (+0x30).
struct UnkItemLifeIds_l8e1cbc {
    u8 pad_0x0[0x30];
    u64 id;
};
__attribute__((visibility("hidden"))) extern UnkItemLifeIds_l8e1cbc* g_unk_7172732460;

struct UnkItemLifeOwner_l8e1cbc {
    u8 pad_0x0[0x220];
    UnkWeakTarget* animation;  // 0x220
};

// A listener that calls back into its owner, with the handle of what it is hooked up to.
struct UnkItemLifeListener_l8e1cbc {
    void** vtable;
    void* owner;                    // 0x8
    u32 (*callback)(char*, char*);  // 0x10
    UnkRefPtr track;                // 0x18

    void Disconnect() {
        if (UnkRefObject* h = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(h)->target)
                fn_710117b3f0(target, this);
            ResetRef(&track.ptr);
        }
    }

    void Connect(UnkWeakTarget* target) {
        Disconnect();
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
        fn_7100316018(target, ref);
        fn_710117b3e8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkItemLife_l8e1cbc {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkItemLifeOwner_l8e1cbc* owner;  // 0x30
    u8 pad_0x38[0x318 - 0x38];
    UnkItemLifeListener_l8e1cbc listener;  // 0x318
    UnkHitInfo_A5_b63* info;               // 0x338
};
static_assert(__builtin_offsetof(UnkItemLife_l8e1cbc, info) == 0x338, "layout");

void fn_71008e1cbc(UnkItemLife_l8e1cbc* self, u32 kind, UnkHitInfo_A5_b63* info) {
    if (char* object = fn_71005c1008(reinterpret_cast<u64>(self->owner)))
        fn_7100a68480(reinterpret_cast<UnkWaterTriggerChange_la68480*>(object), true);
    if (void* target = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner)))
        fn_71009c0f1c(target, g_unk_7172732460->id);
    if (UnkWeakTarget* animation = self->owner->animation) {
        self->listener.owner = self;
        self->listener.callback = fn_71008e2a74;
        self->listener.Connect(animation);
        self->info = info;
        base::reflection::refl_SendActionToTrack(animation, 0xc567047b7a4bf0cf, 0xf4061ff25a2163d6, 1, &g_action_blend_time_default,
                                       &g_anim_time_ref_start);
    } else {
        fn_71008e1ea4(reinterpret_cast<UnkItemLife_l8e1ea4*>(self));
    }
    fn_710116064c(reinterpret_cast<UnkLifeBase_A5_b63*>(self), kind, info);
}

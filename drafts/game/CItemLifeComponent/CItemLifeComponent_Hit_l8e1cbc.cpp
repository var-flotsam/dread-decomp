// CItemLifeComponent's unit (tools/tu_map.py unit 1379): the hit override. Flags the owner's object, listens to
// the owner's animation (+0x220) and sends it an action, or dies at once without one; then the base call.
// Names and layouts are placeholders.
#include "base/reflection/UnkReflStatics.h"
#include "../../../src/game_s2/UnkSpitSend.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CNavMeshItemComponent.h"
#include "game/UnkTU372.h"
#include "game/UnkTU883.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkLifeBase_A5_b63;
struct UnkLifeArg_A5_b63;
struct UnkHitInfo_A5_b63;
void fn_710116064c(UnkLifeBase_A5_b63* self, UnkLifeArg_A5_b63* arg, UnkHitInfo_A5_b63* info);

struct UnkItemLife_l8e1ea4;
void fn_71008e1ea4(UnkItemLife_l8e1ea4* self);

void fn_7100a68480(char* object, bool flag);
u32 fn_71008e2a74(char* p0, char* p1);

// The id the owner's weak target is given (+0x30).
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
    WeakHandle* handle;             // 0x18

    void Bind(void* new_owner, u32 (*new_callback)(char*, char*)) {
        owner = new_owner;
        callback = new_callback;
    }

    void Disconnect() {
        if (WeakHandle* h = handle) {
            if (UnkWeakTarget* target = h->target)
                fn_710117b3f0(target, this);
            ResetRef(&handle);
        }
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

// CLEANUP(steering): barrier: keeps the address of the handle out of a register across the release
void fn_71008e1cbc(UnkItemLife_l8e1cbc* self, u32 kind, UnkHitInfo_A5_b63* info) {
    if (char* object = fn_71005c1008(reinterpret_cast<u64>(self->owner)))
        fn_7100a68480(object, true);
    if (void* target = fn_71002b3b84(reinterpret_cast<UnkWeakTarget*>(self->owner)))
        fn_71009c0f1c(target, g_unk_7172732460->id);
    if (UnkWeakTarget* animation = self->owner->animation) {
        self->listener.Bind(self, fn_71008e2a74);
        UnkItemLifeListener_l8e1cbc* listener = &self->listener;
        listener->Disconnect();
        // &self->listener.handle is computed at the call, not kept in a register from before the release
        asm("" : "+r"(self));
        fn_7100316018(animation, reinterpret_cast<UnkWeakRef*>(&self->listener.handle));
        fn_710117b3e8(listener->handle ? listener->handle->target : nullptr, listener);
        self->info = info;
        base::reflection::refl_EmitU32(animation, 0xc567047b7a4bf0cf, 0xf4061ff25a2163d6, 1, &g_action_blend_time_default,
                                       &g_anim_time_ref_start);
    } else {
        fn_71008e1ea4(reinterpret_cast<UnkItemLife_l8e1ea4*>(self));
    }
    // The base takes the word `kind` (w1); its shared declaration still types it as a pointer.
    fn_710116064c(reinterpret_cast<UnkLifeBase_A5_b63*>(self), reinterpret_cast<UnkLifeArg_A5_b63*>(u64(kind)), info);
}

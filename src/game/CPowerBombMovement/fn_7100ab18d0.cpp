// CPowerBombMovement's unit (tools/tu_map.py unit 1612): the bomb explodes. Flashes the screen, sends the
// explosion event, calls the owner's script, hooks the bomb's listener onto the owner's timeline and
// starts the explosion's damage area.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/CSceneComponent.h"
#include "game/CTimelineComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerMembers.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

__attribute__((visibility("hidden"))) extern u8 g_unk_71727541a0[];  // the explosion event's key
extern u64 g_unk_710164b848;                                         // the timeline id

struct UnkPbOwner_lab18d0 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x1e0 - 0x94];
    UnkScriptCaller* script;  // 0x1e0
    u8 pad_0x1e8[0x40];
    void* shape;  // 0x228
    u8 pad_0x230[0xb8];
    UnkTimelineComponent* timeline;  // 0x2e8
};

struct UnkPowerBomb_lab18d0;
void fn_7100ab2404(UnkPowerBomb_lab18d0* self);

// A listener: the object and function it calls, and the counted link to what it listens to.
struct UnkPbListener_lab18d0 {
    void** vtable;
    UnkPowerBomb_lab18d0* context;               // 0x8
    void (*callback)(UnkPowerBomb_lab18d0*);     // 0x10
    UnkRefPtr track;                             // 0x18

    // Stops listening to what the handle points at, and drops the handle.
    void Detach() {
        if (UnkRefObject* handle = track.ptr) {
            if (UnkWeakTarget* target = static_cast<WeakHandle*>(handle)->target)
                fn_7100a2d4d0(target, this);
            ResetRef(&track.ptr);
        }
    }
    // Listens to `timeline` instead.
    void Attach(UnkTimelineComponent* timeline) {
        Detach();
        UnkWeakRef* ref = reinterpret_cast<UnkWeakRef*>(&track);
        fn_710082efe8(timeline, &ref->handle);
        fn_7100a2d4c8(ref->handle ? ref->handle->target : nullptr, this);
    }
};

struct UnkPowerBomb_lab18d0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkPbOwner_lab18d0* owner;  // 0x30
    u8 pad_0x38[0x480];
    bool field_0x4b8;
    f32 field_0x4bc;
    u8 pad_0x4c0[0x10];
    UnkPbListener_lab18d0 listener;  // 0x4d0

    // vtable slot 0x2f8: starts a damage area at `position`.
    void vf_0x2f8(u32 kind, const base::math::Vector3& position, void* source, u32 a, bool b, u32 c, bool d,
                  f32 radius) {
        typedef void (*Fn)(UnkPowerBomb_lab18d0*, u32, const base::math::Vector3&, void*, u32, bool, u32, bool, f32);
        reinterpret_cast<Fn>(vtable[0x2f8 / 8])(this, kind, position, source, a, b, c, d, radius);
    }
};

void fn_7100ab18d0(UnkPowerBomb_lab18d0* self) {
    {
        void* effects = reinterpret_cast<UnkGameManagerMembers*>(g_unk_7101d47310)->field_0x1078;  // the screen flash player
        base::math::CVector3D color;
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        fn_7101053850(effects, reinterpret_cast<UnkVec_710048a194*>(&color), 0, 1.0f, 0.6f);
    }
    {
        base::math::CVector3D zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        fn_7100e038b0(g_unk_7101d47310, g_unk_71727541a0, reinterpret_cast<UnkVec*>(&zero), 0);
    }
    self->field_0x4b8 = false;
    if (UnkScriptCaller* script = self->owner->script)
        fn_7100305088(script, "OnExplosion", g_empty_text);
    fn_7100d7c828(reinterpret_cast<UnkActor*>(self->owner), &g_unk_710164b848, false);
    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        self->listener.context = self;
        self->listener.callback = fn_7100ab2404;
        self->listener.Attach(timeline);
    }
    self->vf_0x2f8(0x20, self->owner->transform.GetTranslation(), nullptr, 0x2b8, true, 0x2b0, true, self->field_0x4bc);
    if (void* shape = self->owner->shape)
        fn_71009f19b0(shape, false);
}

// behaviortree::CVulkranChaseAction (tools/tu_map.py): starting the action. After the base start
// (fn_7100394bd0), resets the fields at +0x48..+0x63, the id at +0x40 to the empty id, caches the owner's
// (+0x18) AI component (+0x240) cast to CVulkranAIComponent (+0x30) and its +0x10 object cast to
// CCharClassVulkranAIComponent (+0x38), then hooks the callback fn_71006d847c (link at +0x68, handle at +0x80)
// up to the owner's character class (+0x220), as src/game/CChozoWarriorXGlaiveSpinAttack/UnkAttackTrackLink_b54.cpp.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/behaviortree/CBehavior.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CActorComponent.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkSelf;
struct UnkStruct_0x68;
void fn_71006d847c();

struct UnkVulkranTrackLink_A3_b73 {
    u8 pad_0x0[0x8];
    void* context;
    void (*callback)();
};

struct UnkVulkranChase_A3_b73 {
    u8 pad_0x0[0x18];
    UnkActor* owner;
    u8 pad_0x20[0x10];
    ReflectedObject* ai;     // 0x30
    ReflectedObject* cls;    // 0x38
    CStrId id;             // 0x40
    bool field_0x48;
    bool field_0x49;
    u8 pad_0x4a[0x2];
    u32 field_0x4c;
    u32 field_0x50;
    u32 field_0x54;
    bool field_0x58;
    bool field_0x59;
    bool field_0x5a;
    bool field_0x5b;
    f32 field_0x5c;
    f32 field_0x60;
    u8 pad_0x64[0x4];
    UnkVulkranTrackLink_A3_b73 link;  // 0x68
    UnkWeakRef handle;            // 0x80
};

void fn_71006d73f0(UnkVulkranChase_A3_b73* self) {
    fn_7100394bd0(reinterpret_cast<UnkStruct_0x68*>(self));
    self->field_0x48 = false;
    self->field_0x49 = true;
    self->field_0x4c = 0;
    self->field_0x50 = 0;
    self->field_0x54 = 0;
    self->field_0x58 = true;
    self->field_0x59 = false;
    self->field_0x5a = false;
    self->field_0x5b = true;
    self->field_0x5c = -1.0f;
    self->field_0x60 = -1.0f;
    self->id = base::global::CStrId::Empty();
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    ReflectedObject* vulkran = ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71006db2b8()) ? ai : nullptr;
    self->ai = vulkran;
    ReflectedObject* cls =
        vulkran ? reinterpret_cast<ReflectedObject*>(reinterpret_cast<CActorComponent*>(vulkran)->definition) : nullptr;
    self->cls = cls && fn_710009d50c(cls->refl_GetDynamicClass(), fn_71006d85b4()) ? cls : nullptr;
    if (self->owner->field_0x220) {
        UnkVulkranTrackLink_A3_b73* link = &self->link;
        link->context = self;
        link->callback = fn_71006d847c;
        UnkWeakTarget* track = static_cast<UnkWeakTarget*>(self->owner->field_0x220);
        if (WeakHandle* handle = self->handle.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, link);
            if (WeakHandle* p = self->handle.handle) {
                if (--p->ref_count == 0)
                    p->vf_0x10();
                self->handle.handle = nullptr;
            }
        }
        if (track) {
            // &self->handle is computed at the call, not carried in a register from the release above
            asm("" : "+r"(self));
            fn_7100316018(track, &self->handle);
            fn_710117b3e8(self->handle.handle ? self->handle.handle->target : nullptr, link);
        }
    }
}

// CChozoWarriorAIComponent's unit (733): refreshes the linked actor reference when asked, then places the
// linked actor at the owner's position and angles and hands its CChozoWarriorXAIComponent the transformation
// type.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAISmartObjectComponent.h"
#include "game/UnkTU2704.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

#include <atomic>

struct UnkWarriorXSend_b58;
void fn_710048f8b0(UnkWarriorXSend_b58* self);

struct UnkWarriorOwner_l49d190 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkWarriorLinked_l49d190 {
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
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void SetPosition(const base::math::Vector3& position, bool flag);  // 0xd0
    virtual void SetAngle(const base::math::Vector3& angle, bool flag);        // 0xd8

    u8 pad_0x8[0x240 - 0x8];
    base::reflection::ReflectedObject* component;  // 0x240
};

struct UnkWarriorXComponent_l49d190 {
    u8 pad_0x0[0x149cc];
    s32 transformationType;  // 0x149cc
};

// The link's handle target; the object it stands for is at +0x10.
struct UnkWarriorLinkHandle_l49d190 : base::RefCounted {
    std::atomic<void*> object;
    void* Get() const { return object.load(std::memory_order_relaxed); }
};

struct UnkWarriorLinkOwner_l49d190 {
    u8 pad_0x0[0x30];
    UnkWarriorOwner_l49d190* owner;  // 0x30
    u8 pad_0x38[0x149cc - 0x38];
    s32 transformationType;  // 0x149cc
    u8 pad_0x149d0[0x149e0 - 0x149d0];
    u8 linkProperty[0x28];  // 0x149e0
    s32 linkState;          // 0x14a08
    u8 pad_0x14a0c[4];
    base::CountedRef link;  // 0x14a10
};

void fn_710049d190(UnkWarriorLinkOwner_l49d190* self) {
    if (self->linkState == 1) {
        {
            UnkRefPtr ref = fn_710023b580(self->linkProperty);
            fn_7100234f78(&self->link, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        self->linkState = 2;
    }
    auto* handle = static_cast<UnkWarriorLinkHandle_l49d190*>(self->link.ptr);
    if (!handle || !handle->Get())
        return;
    UnkSpawnRegistered_ovb0065* registered = fn_7100360044(handle->Get());
    if (!registered)
        return;
    UnkWarriorLinked_l49d190* linked = reinterpret_cast<UnkWarriorLinked_l49d190*>(
        fn_7101129b08(reinterpret_cast<UnkObj_7101129240*>(registered), false));
    if (!linked)
        return;
    linked->SetPosition(self->owner->xform.GetTranslation(), true);
    linked->SetAngle(self->owner->xform.GetAngle(), true);
    base::reflection::ReflectedObject* component = linked->component;
    if (!component)
        return;
    if (fn_710009d50c(component->refl_GetDynamicClass(), fn_710048db44())) {
        reinterpret_cast<UnkWarriorXComponent_l49d190*>(component)->transformationType = self->transformationType;
        fn_710048f8b0(reinterpret_cast<UnkWarriorXSend_b58*>(component));
    }
}

// CEmmyAIComponent unit (UnkTU811): points the emmy's look-at control (found in the owner's animation
// component) a little below the target actor's position, or releases it when it can't look.
// Names and layouts are placeholders.
#include "base/UnkAtExit.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU399.h"
#include "game/animtree/CLookAtPosControl.h"
#include "types.h"

using base::math::CVector3D;

const base::reflection::CClass* fn_7100c54948();  // CCharClassTrackTargetTrack::refl_GetClass
bool fn_71002d603c(UnkLookAtPosControl_b69* self);
char* fn_71002e288c(char* self, char* id);

struct UnkLookAt_l543484 {
    void** vtable;
    u8 pad_0x8[0x20 - 0x8];
    bool active;  // 0x20
    u8 pad_0x21[0x30 - 0x21];
    f32 field_0x30;
    f32 field_0x34;
    u8 pad_0x38[0x70 - 0x38];
    u32 field_0x70;
    u32 field_0x74;
    u8 pad_0x78[0x84 - 0x78];
    f32 field_0x84;
    f32 field_0x88;
    f32 field_0x8c;

    const base::reflection::CClass* GetClass() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkLookAt_l543484*)>(vtable[0])(this);
    }
    void Refresh() { reinterpret_cast<void (*)(UnkLookAt_l543484*)>(vtable[0x78 / 8])(this); }
    void Release() { reinterpret_cast<void (*)(UnkLookAt_l543484*)>(vtable[0x80 / 8])(this); }
    UnkLookAtPosControl_b69* Control() { return reinterpret_cast<UnkLookAtPosControl_b69*>(this); }
};

struct UnkAnimOwner_l543484 {
    u8 pad_0x0[0x40];
    void* registry;
};

struct UnkMode_l543484 {
    u8 pad_0x0[0x70];
    s32 mode;
};

struct UnkEmmyLook_l543484 {
    void** vtable;
    u8 pad_0x8[0x30 - 0x8];
    UnkActor* owner;

    bool CanLook() {
        return reinterpret_cast<bool (*)(UnkEmmyLook_l543484*, u32, const base::math::CVector2D*,
                                         const base::math::CVector2D*, u32, u32, void*, void*)>(
            vtable[0x448 / 8])(this, 1, &g_unk_7101647780, &g_unk_7101647780, 0, 1, nullptr, nullptr);
    }
};

// The id the look-at control is registered under (+0x1978 of the game manager's id table).
inline const void* LookAtKey_l543484() {
    static UnkGameManagerIdTable s_table asm("g_unk_7101d552d0");
    return reinterpret_cast<const char*>(&s_table) + 0x1978;
}

void fn_7100543484(UnkEmmyLook_l543484* self) {
    void* anim = self->owner->field_0x220;
    if (!anim)
        return;
    const void* key = LookAtKey_l543484();
    UnkLookAt_l543484* look = reinterpret_cast<UnkLookAt_l543484*>(
        fn_71002d57ac(static_cast<UnkAnimOwner_l543484*>(anim)->registry, key));
    if (!look)
        return;
    if (!fn_710009d50c(look->GetClass(), fn_71002e6474()))
        return;

    bool hasTrack = fn_710117b348(static_cast<UnkAnimationComponent*>(anim), fn_7100c54948());
    UnkActor* target = fn_7100d7c990(self->owner);
    bool canLook = self->CanLook();
    UnkMode_l543484* modeObj = static_cast<UnkMode_l543484*>(self->owner->field_0x1b8);
    bool busy = false;
    if (modeObj)
        busy = modeObj->mode == 2;

    if (!target || !hasTrack || !canLook || busy) {
        if (busy) {
            look->field_0x30 = 0.0f;
            look->field_0x34 = 0.0f;
        }
        if (look->active)
            look->Release();
        return;
    }

    bool near = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(anim), 10);
    UnkActor* actor = fn_7100d7c990(self->owner);
    CVector3D pos = {actor->field_0x44, actor->field_0x54, actor->field_0x64};
    pos.y -= 30.0f;
    look->field_0x70 = 1;
    look->field_0x74 = 2;
    CLookAtPosControl_SetTargetPos(look->Control(), pos, -1.0f);
    look->field_0x30 = 0.08f;
    look->field_0x34 = 0.08f;
    look->field_0x88 = near ? -0.45f : -1.2f;
    look->field_0x8c = 0.9f;
    look->field_0x84 = 0.0f;
    fn_71002e288c(reinterpret_cast<char*>(look), reinterpret_cast<char*>(0xe864f8533b15425aULL));
    if (!fn_71002d603c(look->Control()))
        look->Refresh();
}

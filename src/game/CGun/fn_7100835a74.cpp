// CGun unit (tools/tu_map.py unit 1302): stamps the gun with the game time (g_unk_7101d47310 +0x2444),
// runs its vf_0x1c8, turns a pending request (+0x1873) into an active one (+0x1872), hands the actor's
// position (+0x18; +0x44, +0x54, +0x64) to the game manager's set at +0x2028 (fn_710056a010) and lets
// the actor's object at +0x2b0 update (fn_710035131c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU811.h"
#include "types.h"

struct UnkSelf_710035131c;
void fn_710035131c(UnkSelf_710035131c* self);

// The game manager seen from here: the set at +0x2028.
struct UnkGameManagerView_l835a74 {
    u8 pad_0x0[0x2028];
    u8 field_0x2028[1];
};

struct UnkGun_l835a74;

struct UnkGunVtable_l835a74 {
    void* slots[0x1c8 / 8];
    void (*vf_0x1c8)(UnkGun_l835a74* self);
};

struct UnkGun_l835a74 {
    const UnkGunVtable_l835a74* vtable;
    u8 pad_0x8[0x10];
    UnkActor* actor;  // 0x18
    u8 pad_0x20[0x24];
    f32 time;  // 0x44
    u8 pad_0x48[0x182a];
    bool active;   // 0x1872
    bool pending;  // 0x1873
};
static_assert(__builtin_offsetof(UnkGun_l835a74, active) == 0x1872, "UnkGun_l835a74 placeholder layout");

void fn_7100835a74(UnkGun_l835a74* self) {
    const UnkGunVtable_l835a74* vtable = self->vtable;
    self->time = g_unk_7101d47310->field_0x2444;
    vtable->vf_0x1c8(self);
    if (self->pending) {
        self->active = true;
        self->pending = false;
    }
    UnkGameManagerView_l835a74* manager = reinterpret_cast<UnkGameManagerView_l835a74*>(g_unk_7101d47310);
    UnkActor* actor = self->actor;
    base::math::Vector3 pos(actor->field_0x44, actor->field_0x54, actor->field_0x64);
    fn_710056a010(manager->field_0x2028, &pos);
    if (void* object = self->actor->field_0x2b0)
        fn_710035131c(static_cast<UnkSelf_710035131c*>(object));
}

// Unit 1449 (tools/tu_map.py; no reflected class). fn_710097d71c picks a target: the gun owner's
// (fn_710030c5fc) gun named by the id at +0x1240 of the game manager's id table, when it has one that
// accepts (fn_710081b0d0), else the owner's fallback (fn_710099b5b8).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CGrappleBeamComponent.h"
#include "game/CGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkActor1449.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

struct UnkAuraGunOwner;
struct CGrappleBeamGun;

struct UnkTarget1449;

bool fn_710099b5b8(UnkActor1449* self, bool face_target);

struct UnkGunSlot1449 {
    u8 pad_0x0[0x10];
    UnkTarget1449* target;
};

struct UnkGun1449 {
    u8 pad_0x0[0x1888];
    UnkGunSlot1449* slot;
};

static inline const CStrId& Name_1449() {
    return GameManagerIdTable().field_0x1240;
}

struct UnkState1449 {
    u8 pad_0x0[0x8];
    struct {
        u8 pad_0x0[0x8];
        UnkActor1449* field_0x8;
    }* field_0x8;
};

void fn_710097d71c(char* self) {
    UnkActor1449* actor = reinterpret_cast<UnkState1449*>(self)->field_0x8->field_0x8;
    UnkAuraGunOwner* owner = static_cast<UnkAuraGunOwner*>(actor->field_0x38->field_0x30->field_0x2a8);
    fn_7100839ae8(owner, true);
    if (UnkGun1449* gun = reinterpret_cast<UnkGun1449*>(fn_710030c5fc(owner, Name_1449()))) {
        UnkTarget1449* t = gun->slot ? gun->slot->target : nullptr;
        if (fn_710081b0d0(t, true)) {
            fn_710081b510(t);
            return;
        }
    }
    fn_710099b5b8(actor, true);
}

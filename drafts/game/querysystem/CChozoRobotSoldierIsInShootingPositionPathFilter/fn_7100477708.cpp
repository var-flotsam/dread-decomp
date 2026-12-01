#include "types.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkNavMeshHit.h"
#include "base/reflection/CClass.h"
#include "game/UnkTUInit.h"

struct UnkSelf_7100473a08;
UnkNavMeshHit fn_7100473a08(UnkSelf_7100473a08* self, void* owner);

// The part of CChozoRobotSoldierAIComponent this function reads.
struct UnkComponent_7100477708 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x14b84];
    s32 field_0x14b8c;  // 0x14b8c
    u8 pad_0x14b90[0x11980];
    u32 field_0x26510;  // 0x26510: the number of entries in field_0x26514
    u16 field_0x26514[1];  // 0x26514: navigation-mesh cells (capacity not known)
};

struct Unk0_7100477708 {
    u8 pad_0x0[0x240];
    UnkComponent_7100477708* field_0x240;  // 0x240
};

bool fn_7100477708(void* self, Unk0_7100477708* actor, void* owner) {
    if (actor) {
        UnkComponent_7100477708* comp = actor->field_0x240;
        if (comp && fn_710009d50c(comp->refl_GetDynamicClass(), fn_710046ea2c())) {
            if (comp->field_0x14b8c != 0) {
                UnkNavMeshHit hit = fn_7100473a08(reinterpret_cast<UnkSelf_7100473a08*>(comp), owner);
                if (hit.cell != 0xffff && hit.side != 0xff) {
                    const u16* it = comp->field_0x26514;
                    const u16* end = it + comp->field_0x26510;
                    while (it != end) {
                        if (*it == hit.cell)
                            break;
                        ++it;
                    }
                    if (it != end)
                        return false;
                }
            }
        }
    }
    return true;
}

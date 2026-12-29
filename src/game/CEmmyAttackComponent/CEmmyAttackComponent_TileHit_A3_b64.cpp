// CEmmyAttackComponent's unit (tools/tu_map.py): a collision handler. When the other side's object
// (+0x10, +0x10, +0x10) is a CBreakableTileGroup, the hit is taken (true); and when the owner (+0x30) has a
// part at +0x260 that fn_710113d83c says no to, and a CEmmyAIComponent (+0x240) that may act (part
// +0x29418 not active, flag +0x29f26 clear), the tile at the hit's +0x24 (fn_7100ca1ecc), unless of kind
// 2, is broken (state 2) when its state is 1, 2 or 7. Any other object goes to the base handler
// (fn_7101137c8c).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBreakableTileGroup.h"
#include "game/CGrabComponent.h"
#include "game/UnkEmmyAI_b0193.h"
#include "game/UnkEmmyAttackComponent_A3_b64.h"
#include "game/UnkTU39.h"
#include "game/UnkTileQuery_A3_b64.h"
#include "types.h"

struct UnkQueryObj;

bool fn_7101137c8c(UnkEmmyAttackComponent_A3_b64* self, UnkTileHit_A3_b64* hit);

bool fn_710056ab74(UnkEmmyAttackComponent_A3_b64* self, UnkTileHit_A3_b64* hit) {
    base::reflection::ReflectedObject* group = hit->link->link->object;
    if (!group || !fn_710009d50c(group->refl_GetDynamicClass(), fn_7100ca0484()))
        return fn_7101137c8c(self, hit);
    void* part = self->owner->field_0x260;
    base::reflection::ReflectedObject* ai = self->owner->ai;
    if (ai)
        ai = fn_710009d50c(ai->refl_GetDynamicClass(), fn_710053b934()) ? ai : nullptr;
    if (part && !fn_710113d83c(part) && ai) {
        auto* emmy = reinterpret_cast<UnkEmmyAI_b0193*>(ai);
        if (!fn_710002fb70(emmy->field_0x29418) && !emmy->field_0x29f26) {
            if (UnkTileQuery_A3_b64* tile = fn_7100ca1ecc(group, hit->at, nullptr, true)) {
                u32 kind = tile->kind;
                UnkQueryObj* obj = reinterpret_cast<UnkQueryObj*>(tile);
                u32 state = fn_7100c9e960(obj);
                if (kind != 2 && (state == 1 || state == 2 || state == 7)) {
                    fn_7100c9ea08(obj);
                    fn_7100c9e6ac(obj, 2, false, false);
                }
            }
        }
    }
    return true;
}

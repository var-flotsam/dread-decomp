// behaviortree::CStringEqualsCondition's unit (tools/tu_map.py unit 536): unless the id at +0x68 is the
// empty string, resolves it (fn_7100395044) into a string with inline storage and compares that with the
// string at +0x38 (fn_710007f120); false for an empty id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkTunableLine.h"
#include "base/global/CStrId.h"
#include "game/UnkTU57.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"

using base::global::CStrId;

struct UnkCompared_0x30;

struct UnkStringEqualsCondition_A2_b72 {
    u8 pad_0x0[0x38];
    u8 sRawValue[0x30];
    CStrId sBlackboardValue;
};

bool CStringEqualsCondition_CheckBlackboardValueEqualsRawValue(UnkStringEqualsCondition_A2_b72* self) {
    if (self->sBlackboardValue.data == &g_string_pool->empty)
        return false;
    UnkTunableLine str;
    CBehavior_ReadStringProperty(self, &self->sBlackboardValue, reinterpret_cast<UnkInlineString_A2_b72*>(&str));
    return fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(str.str),
                         reinterpret_cast<const UnkCompared_0x30*>(self->sRawValue));
}

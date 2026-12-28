// Updates the flag byte at 0x1a of `other`: a clear flag stays clear, and it is cleared while the
// owner's byte at 0x14b54 is set. Otherwise it becomes the inverse of a flag in the section that the
// blackboard at +0x968 of the global manager names by the string table's id at 0x1150 (the table is a
// function-local static); the named id at 0x717275ac18+0x10 is set to the default id on first use.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU1645.h"
#include "game/UnkTUProperty.h"
#include "types.h"

using base::global::CStrId;

struct UnkOwner_3e7bf8 {
    u8 pad_0x0[0x14b54];
    u8 field_0x14b54;
};

struct UnkOther {
    u8 pad_0x0[0x1a];
    u8 field_0x1a;
};

// A blackboard property definition (game/UnkItemProperties.h): its qualified id is built on first use.

void fn_71003e7bf8(UnkOwner_3e7bf8* self, UnkOther* other) {
    u32 value = other->field_0x1a;
    if (value) {
        if (self->field_0x14b54) {
            value = 0;
        } else {
            bool flag = false;
            CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
            const CStrId& id = GameManagerIdTable().field_0x1150;
            CGameBBPropID& qid = ItemQualifiedId(g_unk_7172759178);
            if (qid.id.data == &g_string_pool->empty)
                fn_7100ae9a10(&qid, ItemSource(g_unk_7172759178), base::global::CStrId::Empty());
            if (CBlackboard::CSection* target = fn_7101047270(blackboard, id))
                fn_710006d11c(target, &qid.id, &flag);
            value = flag ^ 1;
        }
    }
    other->field_0x1a = value;
}

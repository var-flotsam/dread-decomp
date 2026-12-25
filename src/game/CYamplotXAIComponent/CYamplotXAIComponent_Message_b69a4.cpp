// CYamplotXAIComponent unit (tools/tu_map.py): fn_71006f2fdc, copy of fn_71005ccb5c (CInfesterAIComponent):
// after the base handler, a message with its flag at +0x20 set clears the bool property "bCombat" of the
// blackboard section g_unk_71726b7cb8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkTU2702.h"
#include "game/UnkTUProperty.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"
#include "game/UnkTypedValue.h"

using base::global::CStrId;

struct UnkNailongAI_b46a2;
struct UnkNailongMsg_b46a2;

struct UnkYamplotXAI_b69a4 {
    u8 pad_0x0[0x1260];
    CBlackboard blackboard;
};

struct UnkYamplotXMsg_b69a4 {
    u8 pad_0x0[0x20];
    bool field_0x20;
};

u32 fn_71006f2fdc(UnkYamplotXAI_b69a4* self, UnkYamplotXMsg_b69a4* msg) {
    u32 result =
        fn_7101111dc8(reinterpret_cast<UnkNailongAI_b46a2*>(self), reinterpret_cast<UnkNailongMsg_b46a2*>(msg));
    if (msg->field_0x20) {
        CBlackboard* blackboard = &self->blackboard;
        CStrId name("bCombat", true);
        UnkTypedValue v;  // declared here: the original's slot order is name, v, value
        bool value = false;
        if (CBlackboard::CSection* s = fn_71010472e0(blackboard, g_unk_71726b7cb8)) {
            if (!blackboard->field_0xe8) {
                v.type = base::reflection::ValueType<bool>();
                v.value = &value;
                fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&name), &v);
            }
        }
    }
    return result;
}

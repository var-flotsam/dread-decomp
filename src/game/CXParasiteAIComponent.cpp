// The CXParasiteAIComponent unit (tools/tu_map.py: 0x71006e5f24-0x71006ebf9c, whose reflected
// class is CXParasiteAIComponent).
// Holds fn_71006ea3fc (a flag setter that mirrors the flag into the blackboard and the owner's
// timeline component).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkActor.h"
#include "game/UnkTU1102.h"
#include "game/UnkTimelineComponent.h"
#include "game/UnkXParasiteAI.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"
#include "game/UnkTypedValue.h"

struct UnkPropertyName;

extern UnkPropertyName g_unk_717270b8d8 __attribute__((visibility("hidden")));  // the property in it
extern const u64 g_unk_710164a838;                                               // the timeline id

// Sets the flag at +0x146e8. On a change the flag is stored in the blackboard section (unless the
// blackboard is locked), and the owner's timeline component drops the id while the flag is set or
// gets it (with the type id, after a delay of -1) when it is clear and unknown.
void fn_71006ea3fc(UnkXParasiteAI* self, bool value) {
    bool& flag = self->field_0x146e8;
    if (flag == value)
        return;
    flag = value;
    if (CBlackboard::CSection* section = fn_71010472e0(&self->blackboard, g_unk_71726b7cb8)) {
        if (!self->blackboard.field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<bool>();
            v.value = &flag;
            fn_7100332c80(section, &g_unk_717270b8d8, &v);
        }
    }
    UnkTimelineComponent* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8);
    if (!timeline)
        return;
    bool known = fn_7100a2be94(timeline, &g_unk_710164a838);
    if (flag && known)
        fn_7100a2b7b8(timeline, &g_unk_710164a838);
    if (!flag && !known) {
        base::reflection::UnkReflTypeIdArg arg;
        arg.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_710164a838, &arg.id, false, -1.0f);
    }
}

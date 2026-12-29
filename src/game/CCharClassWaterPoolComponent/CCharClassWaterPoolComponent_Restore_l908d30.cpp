// CCharClassWaterPoolComponent (unit 1396): restores the pool from the current scenario's blackboard section: reads
// the stored move count and, for each entry's object, plays its "move", "move2", ... animations up to that count
// and passes the matching hashes on to the object's timeline.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string>

#include "../../game_s2/UnkSpitSend.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU372.h"
#include "game/UnkTU57.h"
#include "game/UnkTUProperty.h"
#include "game/UnkWaterPool.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

extern UnkProperty g_unk_7172734638;

namespace {

struct MoveTarget {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

const u64 kActionKind = 0xf4061ff25a2163d6;

inline CBlackboard::CSection* CurrentSection(CBlackboard* blackboard) {
    CStrId section_id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
    return fn_71010472e0(blackboard, section_id);
}

}  // namespace

void fn_7100908d30(void* component, CBlackboard* blackboard) {
    UnkWaterPool* self = static_cast<UnkWaterPool*>(component);
    CBlackboard::CSection* section = CurrentSection(blackboard);
    if (!section)
        return;
    if (!fn_7100395a30(section, self->field_0xcc0.ids.Find(reinterpret_cast<const CStrId&>(g_unk_7172734638.name)),
                       &self->field_0xcf8))
        return;
    self->field_0xcfc = self->field_0xcf8;
    for (u32 i = 0; i < self->entries.count; ++i) {
        void* animation = static_cast<MoveTarget*>(self->entries.data[i].set.Counted()->field_0x10)->animation;
        if (animation) {
            for (s32 move = 0; move <= self->field_0xcf8; ++move) {
                CRntString name("move");
                if (move > 1)
                    CRntString_AppendCString(&name, std::to_string(move).c_str());
                u64 hash;
                fn_7100066630(&hash, &name);
                base::reflection::UnkReflTypeIdArg mode;
                mode.id = 0;
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                CAnimationComponent_SendActionToTrack(animation, hash, kActionKind, &mode, &g_action_blend_time_default,
                                                      &g_anim_time_ref_start, &mask);
                f32 end = static_cast<f32>(fn_7101177da8(animation, kActionKind));
                fn_7101178010(animation, kActionKind, false, end);
                void* object = self->entries.GrowAt(i).set.Object();
                if (void* timeline = fn_71002b3b84(static_cast<UnkWeakTarget*>(object))) {
                    if (fn_71009c0e24(timeline, CStrId(name, true).data->Key()))
                        fn_71009c0f1c(timeline, CStrId(name, true).data->Key());
                }
            }
        }
        if (self->field_0xcf8 > 0)
            fn_7100000790(self->field_0xd28.Text(), "o", self->owner);
    }
}

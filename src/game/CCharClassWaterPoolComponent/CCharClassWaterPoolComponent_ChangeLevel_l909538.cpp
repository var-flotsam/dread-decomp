// CCharClassWaterPoolComponent (unit 1396): moves the pool `delta` levels up or down, plays the matching
// "move" action on every entry's object and nav mesh item, and stores the level in the scenario's blackboard.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/CEvent.h"
#include "base/global/timeline/TLayers.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/CNavMeshItemComponent.h"
#include "game/CScenario.h"
#include "game/UnkActionSend.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU372.h"
#include "game/UnkTU57.h"
#include "game/UnkTU83.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/UnkWaterPool.h"

#include <string>

using base::global::CRntString;
using base::global::CStrId;

extern UnkProperty g_unk_7172734638;  // "ChangeIdx"

// What an entry's handle names, seen as the object its actions are sent to.
struct UnkWaterActor_l909538 {
    u8 pad_0x0[0x220];
    void* animation;  // 0x220
};

// An action's id, passed by value through memory as the flag sets are.
struct UnkActionKey_l909538 {
    u64 value;
    UnkActionKey_l909538(const CRntString& name) { fn_7100066630(&value, &name); }
    UnkActionKey_l909538(const UnkActionKey_l909538& other) : value(other.value) {}
};

// UnkSendAction (game/UnkActionSend.h) with the id still in its own type.
static inline void SendAction_l909538(void* target, UnkActionKey_l909538 id, u64 track, UnkFlags_7101176ea8 flags,
                                      UnkFlags_7101176ea8 layers) {
    CAnimationComponent_SendActionToTrack(
        target, id.value, track, reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&flags),
        &g_action_blend_time_default, &g_anim_time_ref_start,
        reinterpret_cast<base::reflection::UnkReflTypeIdArg*>(&layers));
}

struct UnkWaterPool_l909538;

static inline void vf_0x230(UnkWaterPool* self, bool rising) {
    reinterpret_cast<void (*)(UnkWaterPool*, bool)>(self->vtable[0x230 / 8])(self, rising);
}

static inline f32 Level(UnkWaterPool* self) {
    return self->field_0xd00.count
               ? *fn_71000d4a50(reinterpret_cast<UnkFrameVector<f32>*>(&self->field_0xd00), self->field_0xcf8)
               : -1.0f;
}

void fn_7100909538(UnkWaterPool_l909538* pool, s32 delta) {
    UnkWaterPool* self = reinterpret_cast<UnkWaterPool*>(pool);
    if (self->field_0xcf8 == 0)
        fn_7100000790(self->field_0xd28.Text(), "o", self->owner);

    f32 before = Level(self);
    self->field_0xcfc = self->field_0xcf8;
    s32 wanted = self->field_0xcf8 + delta;
    s32 count = self->field_0xd00.count;
    self->field_0xcf8 = wanted > 0 ? (wanted < count ? wanted : count) : 0;
    f32 now = Level(self);
    vf_0x230(self, before < now);

    for (u32 i = 0; i < self->entries.count; ++i) {
        CRntString action("move");
        if (self->field_0xcf8 >= 2)
            CRntString_AppendCString(&action, std::to_string(self->field_0xcf8).c_str());

        void* animation =
            static_cast<UnkWaterActor_l909538*>(self->entries.GrowAt(i).set.Counted()->field_0x10)->animation;
        if (animation)
            SendAction_l909538(animation, UnkActionKey_l909538(action), 0xf4061ff25a2163d6, 0,
                               base::global::timeline::AllLayers().bits);

        void* item = fn_71002b3b84(static_cast<UnkWeakTarget*>(self->entries.GrowAt(i).set.Object()));
        if (item && fn_71009c0e24(item, CStrId(action, true).data->string.key))
            fn_71009c0f1c(item, CStrId(action, true).data->string.key);
    }

    UnkGameManager* manager = g_unk_7101d47310;
    CBlackboard* blackboard = &manager->field_0x968;
    CStrId scenario = fn_71011a2fbc(manager->field_0x608);
    CGameBBPropID* name = self->field_0xcc0.ids.Find(reinterpret_cast<const CStrId&>(g_unk_7172734638.name));
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, scenario)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<s32>();
            v.value = &self->field_0xcf8;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(name), &v);
        }
    }
}

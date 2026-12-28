// CPoisonFlyAIComponent unit (tools/tu_map.py): a message handler override. After the base AI
// component's handler (fn_710036974c), the lazily created manager's part at +0x80 forgets the owner
// (fn_710063a748, as in src/game/CPoisonFlyDiveAttack/CPoisonFlyDiveAttack_3.cpp). When the
// message's flag (+8) is set, a parameter block (vtable 0x7101a2e208, as in
// src/game/CChozoCommanderAIComponent/fn_7100453eec.cpp) goes to the owner's object at +0x218;
// otherwise the flag at +0x121e is stored in the blackboard section (as fn_71006395fc in
// CPoisonFlyAIComponent_b36.cpp).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CAutsharpAIComponent.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/CPoisonFlyAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU958.h"
#include "game/UnkTUProperty.h"
#include "game/behaviortree/CBehavior.h"
#include "types.h"
#include "game/UnkTypedValue.h"

// As src/game/CSclawkAIComponent/CSclawkAIComponent_b44.cpp declares it.
struct UnkSclawkAI_b44a2;
struct UnkSclawkMessage_b44a2;

struct UnkEffectSink;

struct UnkPoisonFlyOwner_b55 {
    u8 pad_0x0[0x218];
    UnkEffectSink* field_0x218;
};

struct UnkPoisonFlyAI_b55 {
    u8 pad_0x0[0x30];
    UnkPoisonFlyOwner_b55* owner;
    u8 pad_0x38[0x11e6];
    bool field_0x121e;
    u8 pad_0x121f[0x41];
    CBlackboard field_0x1260;
};

struct UnkPoisonFlyMessage_b55 {
    u8 pad_0x0[8];
    bool field_0x8;
};

struct UnkPoisonFlyParams_b55 {
    void** vtable;
    u32 field_0x8;
    u8 field_0xc;
    u8 pad_0xd[7];
    u8 field_0x14;
    u8 pad_0x15[3];
    base::math::CVector3D field_0x18;
    bool field_0x24;
    u8 pad_0x25[3];
    base::math::CVector3D field_0x28;
    bool field_0x34;
    u8 pad_0x35[3];
    u32 field_0x38;
    u8 field_0x3c;
    u8 field_0x3d;
};

u32 fn_71006394d0(UnkPoisonFlyAI_b55* self, UnkPoisonFlyMessage_b55* msg) {
    u32 result = fn_710036974c(reinterpret_cast<UnkSclawkAI_b44a2*>(self),
                               reinterpret_cast<UnkSclawkMessage_b44a2*>(msg));
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 3));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    fn_710063a748(manager->pad_0x0 + 0x80, reinterpret_cast<UnkActor*>(self->owner));
    if (msg->field_0x8) {
        UnkEffectSink* sink = self->owner->field_0x218;
        UnkPoisonFlyParams_b55 params;
        params.field_0x14 = 0;
        params.field_0x18 = {};
        params.field_0x24 = false;
        params.field_0x28 = {};
        params.field_0x34 = false;
        params.vtable = g_unk_7101a2e208 + 2;
        params.field_0x8 = 0;
        params.field_0x38 = 3;
        params.field_0x3c = 0;
        params.field_0x3d = 1;
        params.field_0xc = 1;
        fn_71010c7e6c(sink, &params, 1);
    } else {
        CBlackboard* blackboard = &self->field_0x1260;
        UnkTypedValue v;
        bool copy = self->field_0x121e;
        if (CBlackboard::CSection* s = fn_71010472e0(blackboard, g_unk_71726b7cb8)) {
            if (!blackboard->field_0xe8) {
                v.type = base::reflection::ValueType<bool>();
                v.value = &copy;
                fn_7100332c80(s, &g_unk_71726fa598, &v);
            }
        }
    }
    return result;
}

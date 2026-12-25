// CChozoWarriorXUltimateGrabAttack's unit (tools/tu_map.py unit 718): starts the grab. Works out where the two
// bodies stand, puts them there when asked, faces the animations, listens to both of them and hands the grab to
// the player's grab component.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkNoArg.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActorComponent.h"
#include "game/CAnimationComponent.h"
#include "game/CChozoCommanderKiGrabAttack.h"
#include "game/CEnemyMovement.h"
#include "game/CGrabComponent.h"
#include "game/CInventoryComponent.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "game/UnkXformNode.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkWarriorAI;
struct UnkUltimateGrabAttack_l487bb0;
struct UnkUltimateGrabPlace_l487bb0;

f32 CChozoWarriorAIComponent_GetOffsetPathEndX(UnkWarriorAI* self);
f32 CChozoWarriorAIComponent_GetOffsetPathStartX(UnkWarriorAI* self);
void fn_71004885b0(UnkUltimateGrabAttack_l487bb0* self, UnkUltimateGrabPlace_l487bb0* out, UnkNoArg, UnkNoArg, u32,
                   f32 reach);
u32 fn_710048c10c(char* p0, char* p1);
u32 fn_710048c124(char* p0, char* p1);
void fn_7101156fe8(void* obj);

extern CStrId g_unk_71726cf4e8 __attribute__((visibility("hidden")));  // the grab's action
extern CStrId g_unk_71726cf4f0 __attribute__((visibility("hidden")));  // the one for a grab in the air

// A word with a copy constructor of its own.
struct UnkGrabGround_l487bb0 {
    u32 bits;
    UnkGrabGround_l487bb0(const UnkGrabGround_l487bb0& o) : bits(o.bits) {}
};

// GrabLimits of game/GrabDescription.h, with members that copy word by word.
struct UnkGrabLimits_l487bb0 {
    Vector3 min;
    Vector3 max;
    f32 other_max_drop;
    f32 owner_max_drop;
    UnkGrabGround_l487bb0 other_ground;
    UnkGrabGround_l487bb0 owner_ground;
};
static_assert(sizeof(UnkGrabLimits_l487bb0) == 0x28, "layout");

// GrabDescription of game/GrabDescription.h.
struct UnkGrabDescription_l487bb0 {
    s32 kind;             // 0x0
    CStrId other_class;   // 0x8
    CStrId action;        // 0x10
    CStrId other_action;  // 0x18
    bool send_actions;    // 0x20
    u32 field_0x24;
    bool field_0x28;
    bool disabled;  // 0x29
    bool field_0x2a;
    bool field_0x2b;
    bool field_0x2c;
    s32 sync_mode;                       // 0x30
    UnkGrabLimits_l487bb0 limits;        // 0x34
    UnkGrabLimits_l487bb0 start_limits;  // 0x5c
};
static_assert(sizeof(UnkGrabDescription_l487bb0) == 0x88, "layout");

// Where the two bodies stand for the grab.
struct UnkUltimateGrabPlace_l487bb0 {
    bool active = false;
    bool snap = false;                         // the bodies move there at once
    Vector3 origin = Vector3(0.0f, 0.0f, 0.0f);  // 0x4
    Vector3 field_0x10 = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 field_0x1c = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 field_0x28 = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 player_position = Vector3(0.0f, 0.0f, 0.0f);  // 0x34
    Vector3 player_right = Vector3(0.0f, 0.0f, 0.0f);     // 0x40
    Vector3 position = Vector3(0.0f, 0.0f, 0.0f);         // 0x4c
    Vector3 right = Vector3(0.0f, 0.0f, 0.0f);            // 0x58
    Vector3 up = Vector3(0.0f, 1.0f, 0.0f);               // 0x64
    Vector3 field_0x70 = Vector3(0.0f, 0.0f, 0.0f);
    Vector3 field_0x7c = Vector3(0.0f, 0.0f, 0.0f);
};
static_assert(sizeof(UnkUltimateGrabPlace_l487bb0) == 0x88, "layout");

// A callback registered with an animation, which it refers to weakly.
struct UnkUltimateGrabLink_l487bb0 {
    u8 pad_0x0[0x8];
    void* object;    // 0x8
    void* function;  // 0x10
    UnkWeakRef ref;  // 0x18

    void Disconnect() {
        if (WeakHandle* handle = ref.handle) {
            if (UnkWeakTarget* target = handle->target)
                fn_710117b3f0(target, this);
            ResetRef(&ref.handle);
        }
    }

    void Connect(UnkWeakTarget* target) {
        fn_7100316018(target, &ref);
        fn_710117b3e8(ref.handle ? ref.handle->target : nullptr, this);
    }

    void Listen(void* self, u32 (*callback)(char*, char*), UnkActorTarget* animation) {
        object = self;
        function = reinterpret_cast<void*>(callback);
        Disconnect();
        if (animation)
            Connect(reinterpret_cast<UnkWeakTarget*>(animation));
    }
};

struct UnkUltimateGrabCharClass_l487bb0 {
    u8 pad_0x0[0x68];
    UnkGrabDescription_l487bb0* grab;  // 0x68
};

struct UnkUltimateGrabComponent_l487bb0 {
    u8 pad_0x0[0x10];
    ReflectedObject* char_class;  // 0x10
};

// What the actor's +0x1f8 component is asked for and given back.
struct UnkUltimateGrabTracker_l487bb0 {
    void** vtable;

    void* vf_0x2a8() { return reinterpret_cast<void* (*)(UnkUltimateGrabTracker_l487bb0*)>(vtable[0x2a8 / 8])(this); }
    void vf_0x2b0(void* entry) {
        reinterpret_cast<void (*)(UnkUltimateGrabTracker_l487bb0*, void*)>(vtable[0x2b0 / 8])(this, entry);
    }
};

struct UnkUltimateGrabActor_l487bb0 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform xform;  // 0x38
    u8 pad_0x94[0x1f0 - 0x94];
    ReflectedObject* movement;                // 0x1f0
    UnkUltimateGrabTracker_l487bb0* tracker;  // 0x1f8
    u8 pad_0x200[0x218 - 0x200];
    UnkEffectSink* effects;     // 0x218
    UnkActorTarget* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x260 - 0x248];
    UnkUltimateGrabComponent_l487bb0* grab;  // 0x260
    u8 pad_0x268[0x270 - 0x268];
    UnkInventory* inventory;  // 0x270
    u8 pad_0x278[0x280 - 0x278];
    void* field_0x280;

    void SetPosition(const Vector3& position) {
        reinterpret_cast<void (*)(UnkUltimateGrabActor_l487bb0*, const Vector3*, u32)>(vtable[0xd0 / 8])(
            this, &position, 1);
    }
    void SetAngle(const Vector3& angle) {
        reinterpret_cast<void (*)(UnkUltimateGrabActor_l487bb0*, const Vector3*, u32)>(vtable[0xd8 / 8])(this,
                                                                                                         &angle, 1);
    }
};
static_assert(__builtin_offsetof(UnkUltimateGrabActor_l487bb0, field_0x280) == 0x280, "layout");

struct UnkUltimateGrabAI_l487bb0 {
    u8 pad_0x0[0x30];
    UnkUltimateGrabActor_l487bb0* owner;  // 0x30
    u8 pad_0x38[0x149a4 - 0x38];
    f32 floor_y;  // 0x149a4
};

struct UnkUltimateGrabStage_l487bb0 {
    u8 pad_0x0[0x10];
    u32 id;  // 0x10
};

struct UnkUltimateGrabAttack_l487bb0 {
    u8 pad_0x0[0x8];
    UnkUltimateGrabActor_l487bb0* owner;  // 0x8
    u8 pad_0x10[0x30];
    UnkUltimateGrabLink_l487bb0 owner_link;   // 0x40
    UnkUltimateGrabLink_l487bb0 player_link;  // 0x60
    u8 pad_0x80[0x10];
    UnkUltimateGrabStage_l487bb0* stage;  // 0x90
    u8 pad_0x98[0x688 - 0x98];
    UnkUltimateGrabPlace_l487bb0 place;  // 0x688
};
static_assert(__builtin_offsetof(UnkUltimateGrabAttack_l487bb0, place) == 0x688, "layout");

// Whether the object is of the class `Type` answers.
template <const CClass* (*Type)()>
static inline bool Is_l487bb0(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), Type());
}

static inline const CGameBBPropID& GetQualifiedId(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), base::global::CStrId::Empty());
    return qid;
}

// Sets `forward` to the cross product of the two, a component at a time.
static inline void SetForward(Vector3& forward, const Vector3& up, const Vector3& right) {
    forward.x = up.y * right.z - up.z * right.y;
    forward.y = up.z * right.x - up.x * right.z;
    forward.z = up.x * right.y - up.y * right.x;
}

// CLEANUP(steering): fixed-store: three runs of the effect parameters' members are zeroed in one block each
void fn_7100487bb0(UnkUltimateGrabAttack_l487bb0* self, f32 reach, u32 kind, bool snap) {
    ReflectedObject* object = self->owner->grab->char_class;
    UnkUltimateGrabCharClass_l487bb0* char_class =
        reinterpret_cast<UnkUltimateGrabCharClass_l487bb0*>(Is_l487bb0<fn_7100790104>(object) ? object : nullptr);
    if (!char_class->grab)
        return;

    alignas(UnkGrabDescription_l487bb0) u8 storage[sizeof(UnkGrabDescription_l487bb0)];
    UnkGrabDescription_l487bb0& grab = *new (storage) UnkGrabDescription_l487bb0(*char_class->grab);
    grab.kind = 2;
    grab.field_0x24 = 0;
    grab.sync_mode = 1;
    {
        UnkUltimateGrabPlace_l487bb0 place;
        place.origin = self->owner->xform.GetTranslation();
        fn_71004885b0(self, &place, UnkNoArg(), UnkNoArg(), 0, reach);
        self->place = place;
    }
    if (snap)
        self->place.snap = true;
    if (self->place.active) {
        fn_7100df31b8(g_unk_7101d47310, true, true, 1, CStrId::Empty(), true);
        if (UnkUltimateGrabTracker_l487bb0* tracker = self->owner->tracker) {
            if (void* entry = tracker->vf_0x2a8())
                self->owner->tracker->vf_0x2b0(entry);
        }

        ReflectedObject* ai_object = self->owner->ai;
        if (ai_object && !Is_l487bb0<fn_710048db44>(ai_object))
            ai_object = nullptr;
        UnkUltimateGrabAI_l487bb0* ai = reinterpret_cast<UnkUltimateGrabAI_l487bb0*>(ai_object);
        UnkWarriorAI* warrior = reinterpret_cast<UnkWarriorAI*>(ai_object);
        const f32 kFar = 3.40282347e+38f;
        grab.start_limits.max = Vector3(CChozoWarriorAIComponent_GetOffsetPathEndX(warrior) - 100.0f, kFar, 0.0f);
        grab.start_limits.min = Vector3(CChozoWarriorAIComponent_GetOffsetPathStartX(warrior) + 100.0f, -kFar, 0.0f);
        grab.limits.max = Vector3(CChozoWarriorAIComponent_GetOffsetPathEndX(warrior) - 100.0f, kFar, 0.0f);
        grab.limits.min = Vector3(CChozoWarriorAIComponent_GetOffsetPathStartX(warrior) + 100.0f, -kFar, 0.0f);
        grab.action = g_unk_71726cf4e8;
        if (ai->owner->xform.m[1][3] > ai->floor_y + 50.0f)
            grab.action = g_unk_71726cf4f0;
        grab.other_action = grab.action;
        grab.send_actions = true;
        grab.field_0x2a = true;
        grab.field_0x2c = false;

        UnkUltimateGrabActor_l487bb0* player =
            reinterpret_cast<UnkUltimateGrabActor_l487bb0*>(fn_7100dec788(g_unk_7101d47310));
        if (self->place.snap) {
            Matrix44 frame;
            {
                Vector3 forward;
                SetForward(forward, self->place.up, self->place.right);
                fn_71000769f0(&frame, &forward, &self->place.up, &self->place.right, &self->place.position);
            }
            self->owner->SetPosition(Vector3(frame.m[3], frame.m[7], frame.m[11]));
            Vector3 angle = fn_7100076acc(reinterpret_cast<const Transform*>(&frame));
            self->owner->SetAngle(angle);
            if (UnkEffectSink* effects = self->owner->effects) {
                UnkEffectParams_b0117 params;
                params.field_0xc = 0;
                params.field_0x14 = 0;
                __builtin_memset(params.field_0x18, 0, 13);
                __builtin_memset(params.field_0x28, 0, 13);
                params.vtable = g_unk_7101a24db8 + 2;
                params.field_0x3d = 0;
                params.field_0x3f = 0;
                params.field_0x41 = 0;
                params.field_0x52 = 0;
                __builtin_memset(params.field_0x44, 0, 13);
                params.field_0x38 = 1;
                fn_71010c7e6c(effects, &params, 0);
            }
            {
                Matrix44 player_frame;
                {
                    Vector3 forward;
                    SetForward(forward, self->place.up, self->place.player_right);
                    fn_71000769f0(&player_frame, &forward, &self->place.up, &self->place.player_right,
                                  &self->place.player_position);
                }
                player->SetPosition(Vector3(player_frame.m[3], player_frame.m[7], player_frame.m[11]));
                player->SetAngle(fn_7100076acc(reinterpret_cast<const Transform*>(&player_frame)));
            }
        }

        UnkActorTarget* animation = self->owner->animation;
        fn_710117662c(animation, self->place.right.x > 0.0f ? 4 : 5, 0, false, false, -1.0f);
        fn_7101178e08(animation, self->place.right.x > 0.0f ? 5 : 4, false, false, -1.0f);
        self->owner_link.Listen(self, fn_710048c10c, animation);

        ReflectedObject* movement = self->owner->movement;
        if (movement && !Is_l487bb0<fn_71010c74e0>(movement))
            movement = nullptr;
        fn_710024fa0c(reinterpret_cast<UnkStruct_710024fa0c*>(movement), false);

        if (self->stage && self->stage->id == 12) {
            UnkInventory* inventory =
                reinterpret_cast<UnkUltimateGrabActor_l487bb0*>(fn_7100defcd4(g_unk_7101d47310))->inventory;
            if (inventory)
                fn_71011428bc(inventory, GetQualifiedId(g_unk_717275ab18));
        }

        self->player_link.Listen(self, fn_710048c124, player->animation);
        if (player->field_0x280)
            fn_7101156fe8(player->field_0x280);
        if (player->grab)
            fn_710113d940(player->grab, reinterpret_cast<UnkKraidGrab_b57a4*>(&grab), self->owner);
    }
    fn_7100431cec(&grab);
}

// CInfesterBallAIComponent's unit (tools/tu_map.py, unit 898): the start. It resets the roll state, picks the
// roll direction from the body's matrix, queues the first request and resets the owner's timeline entry.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/UnkReflStatics.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkBroadphaseObject.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXformNode.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector2D;

extern base::global::CStrId g_unk_71726ecb78 __attribute__((visibility("hidden")));
extern const base::math::CVector2D g_unk_7101647780;
struct UnkInfesterBallKey_l5cf038;
extern UnkInfesterBallKey_l5cf038 g_unk_710164a118;

struct UnkInfesterBallOwner_l5cf038 {
    void** vtable;
    u8 pad_0x8[0x218 - 0x8];
    void* movement;  // 0x218
    u8 pad_0x220[0x2a0 - 0x220];
    UnkCollisionContainer* collision;  // 0x2a0
    u8 pad_0x2a8[0x2e8 - 0x2a8];
    UnkTimelineComponent* timeline;  // 0x2e8

    void vf_0xd8(const base::math::Vector3& angle, bool flag) {
        reinterpret_cast<void (*)(UnkInfesterBallOwner_l5cf038*, const base::math::Vector3&, bool)>(vtable[0xd8 / 8])(
            this, angle, flag);
    }
};

struct UnkInfesterBallTuning_l5cf038 {
    u8 pad_0x0[0x50c];
    f32 duration;
};

struct UnkInfesterBallBody_l5cf038 {
    u8 pad_0x0[0x38];
    Transform xform;
};

// An object and the function to call on it.
struct UnkInfesterBallCallback_l5cf038 {
    void* object;
    void* function;
};

struct UnkInfesterBallOptVec_l5cf038 {
    bool set;
    CVector2D value;
};

struct UnkInfesterBallRequests_l5cf038 {
    bool field_0x1470e;
    bool field_0x1470f;
    bool field_0x14710;
    bool field_0x14711;
    bool field_0x14712;
    bool field_0x14713;
    bool field_0x14714;
};

// A direction along the ground: right, or its negation.
struct UnkInfesterBallDir_l5cf038 {
    f32 x;
    f32 y;
    UnkInfesterBallDir_l5cf038(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkInfesterBallDir_l5cf038(const UnkInfesterBallDir_l5cf038& o) : x(o.x), y(o.y) {}
    UnkInfesterBallDir_l5cf038 operator-() const { return UnkInfesterBallDir_l5cf038(-x, -y); }
    static UnkInfesterBallDir_l5cf038 Side(bool right_side) {
        const UnkInfesterBallDir_l5cf038 right(1.0f, 0.0f);
        return right_side ? right : -right;
    }
};

struct UnkInfesterBallAI_l5cf038 {
    u8 pad_0x0[0x30];
    UnkInfesterBallOwner_l5cf038* owner;
    u8 pad_0x38[0x1590 - 0x38];
    UnkInfesterBallCallback_l5cf038 field_0x1590;
    u8 pad_0x15a0[0x146c8 - 0x15a0];
    void* movement;                         // 0x146c8
    UnkInfesterBallTuning_l5cf038* tuning;  // 0x146d0
    UnkInfesterBallCallback_l5cf038 field_0x146d8;
    f32 duration;                       // 0x146e8
    f32 time;                           // 0x146ec
    UnkInfesterBallBody_l5cf038* body;  // 0x146f0
    u8 pad_0x146f8[0x14704 - 0x146f8];
    bool field_0x14704;
    u32 state;  // 0x14708
    bool field_0x1470c;
    bool reverse;                              // 0x1470d
    UnkInfesterBallRequests_l5cf038 requests;  // 0x1470e
    u8 pad_0x14715[0x14720 - 0x14715];
    UnkInfesterBallOptVec_l5cf038 field_0x14720;
    UnkInfesterBallOptVec_l5cf038 field_0x1472c;
    UnkInfesterBallOptVec_l5cf038 field_0x14738;
    UnkSegment2D field_0x14744;
    u8 pad_0x1475c[4];
    f32 phase;  // 0x14760
    u8 pad_0x14764[0x14770 - 0x14764];
    bool field_0x14770;
    u8 pad_0x14771[3];
    f32 blend;      // 0x14774
    UnkInfesterBallDir_l5cf038 dir;  // 0x14778
    u64 field_0x14780;

    void SetReverse(bool value) {
        reverse = value;
        dir = UnkInfesterBallDir_l5cf038::Side(value);
    }
};
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cf038, field_0x14744) == 0x14744, "layout");
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cf038, field_0x14780) == 0x14780, "layout");
static_assert(__builtin_offsetof(UnkInfesterBallAI_l5cf038, phase) == 0x14760, "layout");

struct UnkBallAI_l5cf2e8;
bool fn_71005cf2e8(UnkBallAI_l5cf2e8* self);
char* fn_71005d2630(char* p0);
void fn_71005d2634(void* self, void* a1, void* a2, bool a3, void* a4, void* a5, void* a6, void* a7, void* a8);

inline bool IsNearZero_l5cf038(f32 value) {
    return value - 0.01f <= 0.0f && value + 0.01f >= 0.0f;
}

void fn_71005cf038(UnkInfesterBallAI_l5cf038* self) {
    fn_7100369650(reinterpret_cast<char*>(self));
    self->movement = self->owner->movement;
    if (UnkCollisionObject* entry = fn_71008640a4(self->owner->collision, &g_unk_71726ecb78))
        fn_7100d35a98(reinterpret_cast<UnkEntry*>(entry), true);

    self->owner->vf_0xd8(base::math::Vector3(0.0f, -1.5707964f, 0.0f), true);

    self->state = 0;
    self->duration = self->tuning->duration;
    self->time = 0.0f;
    self->field_0x14780 = 0;
    self->field_0x14704 = false;
    self->field_0x1470c = false;
    self->field_0x14770 = false;
    self->requests = UnkInfesterBallRequests_l5cf038();
    self->field_0x14720.set = true;
    self->field_0x1472c.set = false;
    self->field_0x14738.set = false;
    self->blend = 0.0f;
    self->phase = 0.0f;
    {
        // field_0x14 is unset in the original.
        UnkSegment2D empty;
        empty.start = CVector2D{0.0f, 0.0f};
        empty.end = CVector2D{0.0f, 0.0f};
        empty.field_0x10 = -1.0f;
        fn_7100125b44(&self->field_0x14744, &empty);
    }
    self->field_0x14720.value.x = g_unk_7101647780.x;
    self->field_0x14720.value.y = g_unk_7101647780.y;
    self->field_0x146d8.object = self;
    self->field_0x146d8.function = reinterpret_cast<void*>(fn_71005d2630);
    self->field_0x1590.object = self;
    self->field_0x1590.function = reinterpret_cast<void*>(fn_71005d2634);

    // Roll the way the body faces; when it faces neither way, by its up axis.
    const f32 facing = self->body->xform.GetMatrix().m[2];
    if (IsNearZero_l5cf038(facing)) {
        if (self->body->xform.GetMatrix().m[1] < 0.0f)
            self->SetReverse(false);
        else
            self->SetReverse(true);
    } else {
        self->SetReverse(self->body->xform.GetMatrix().m[2] < 0.0f);
    }

    if (fn_71005cf2e8(reinterpret_cast<UnkBallAI_l5cf2e8*>(self)))
        self->requests.field_0x1470f = true;
    else
        self->requests.field_0x14710 = true;

    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        base::reflection::UnkReflTypeIdArg mask;
        mask.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, reinterpret_cast<const u64*>(&g_unk_710164a118), &mask.id, false, -1.0f);
    }
}

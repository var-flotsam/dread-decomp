// CGoliathXBurstProjectionBombsAttack's unit: starts the attack. Plays one of the two attack animations (the second
// while a "walkback" action is playing), hands the owner's navigation (+0x298) a parameter block and picks the side
// (fn_7100584590).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CGoliathXBurstProjectionBombsAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU2702.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::UnkReflValue;

extern const UnkAnimKey_l38ce9c g_unk_7101649fc8;

struct UnkBombsAttack_l584590;
void fn_7100584590(UnkBombsAttack_l584590* self);

// The unit's ids of the two attack animations.
#if defined(__aarch64__)
static const CStrId s_walk_end asm("g_unk_71726e55b8")("walk_end2burstbomb", true);
static const CStrId s_walkback_end asm("g_unk_71726e55c0")("walkback_end2burstbomb", true);
#else
// The port: they stay in the game's image, which its static initialiser (fn_71005865e0) sets.
static const CStrId& s_walk_end = reinterpret_cast<const CStrId&>(g_unk_71726e55b8);
static const CStrId& s_walkback_end = reinterpret_cast<const CStrId&>(g_unk_71726e55c0);
#endif

// The parameter block's options: a value and whether it was given.
template <class T>
struct UnkOption_l585acc {
    T value;
    bool set;

    UnkOption_l585acc() : set(false) {}
    void Set(const T& v) {
        value = v;
        set = true;
    }
};

struct UnkOptionVec_l585acc {
    f32 x;
    f32 y;
    f32 z;

    UnkOptionVec_l585acc() : x(0.0f), y(0.0f), z(0.0f) {}
    UnkOptionVec_l585acc(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

struct UnkOptionCallback_l585acc {
    void* context;
    void (*fn)();

    UnkOptionCallback_l585acc() : context(nullptr), fn(nullptr) {}
    UnkOptionCallback_l585acc(void* context_, void (*fn_)()) : context(context_), fn(fn_) {}
};

struct UnkOptionValue_l585acc : UnkReflValue {
    UnkOptionValue_l585acc() {
        data = nullptr;
        type = nullptr;
        alloc_flags = 2;
        by_reference = 1;
    }
};

// What every kind of block has.
struct UnkParamsBase_l585acc {
    void** vtable;
    UnkOption_l585acc<UnkOptionVec_l585acc> direction;      // 0x8
    UnkOption_l585acc<f32> field_0x18;
    UnkOptionCallback_l585acc on_end;  // 0x20
    bool has_on_end;                       // 0x30
    u32 kind;

    explicit UnkParamsBase_l585acc(void** vtable_) : vtable(vtable_), has_on_end(false) {}
    void SetOnEnd(const UnkOptionCallback_l585acc& callback) {
        on_end = callback;
        has_on_end = true;
    }
};

struct UnkGotoParams_l585acc : UnkParamsBase_l585acc {
    // The options, each with the flag that says whether it was given.
    f32 field_0x38;
    bool has_field_0x38;
    bool field_0x3d;
    bool has_field_0x3d;
    bool field_0x3f;
    bool has_field_0x3f;
    UnkOptionCallback_l585acc field_0x48;
    bool has_field_0x48;  // 0x58
    u8 pad_0x59[0xf];
    bool has_field_0x60;  // 0x68
    bool field_0x69;
    bool has_field_0x69;
    UnkOption_l585acc<UnkOptionValue_l585acc> target;  // 0x70

    UnkGotoParams_l585acc()
        : UnkParamsBase_l585acc(g_unk_7101a25b38 + 2), has_field_0x38(false), has_field_0x3d(false),
          has_field_0x3f(false), has_field_0x48(false), has_field_0x60(false), has_field_0x69(false) {
        kind = 1;
    }
    ~UnkGotoParams_l585acc() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&target.value);
    }
};
static_assert(sizeof(UnkGotoParams_l585acc) == 0x90, "UnkGotoParams_l585acc layout");

struct UnkBombsAttack_l585acc {
    u8 pad_0x0[0x8];
    UnkActor* owner;
    u8 pad_0x10[4];
    bool field_0x14;
};

struct alignas(8) UnkPlayFlags_l585acc {
    u32 bits;

    explicit UnkPlayFlags_l585acc(u32 bits) : bits(bits) {}
    UnkPlayFlags_l585acc(const UnkPlayFlags_l585acc& other) : bits(other.bits) {}
};

static inline bool IsPlaying_l585acc(void* animation, const CStrId& name) {
    return CAnimationComponent_IsPlayingActionNameContaining(
        static_cast<UnkStruct_710117af10*>(animation),
        reinterpret_cast<UnkCls_710117af10**>(const_cast<CStrId*>(&name)), false);
}

static inline void Play_l585acc(void* ai, const CStrId& anim, UnkPlayFlags_l585acc flags) {
    fn_7101110964(static_cast<UnkInPathPatrolAI_l38ce9c*>(ai), &anim, &g_unk_7101649fc8,
                  reinterpret_cast<const UnkAnimFlags_l38ce9c*>(&flags), -1.0f, 0.0f);
}

void fn_7100585acc(UnkBombsAttack_l585acc* self) {
    self->field_0x14 = false;
    void* animation = self->owner->field_0x220;
    void* navigation = self->owner->field_0x298;
    if (animation && navigation) {
        CStrId anim = IsPlaying_l585acc(animation, CStrId("walkback", true)) ? s_walkback_end : s_walk_end;
        Play_l585acc(self->owner->field_0x240, anim, UnkPlayFlags_l585acc(1));
    }
    UnkGotoParams_l585acc params;
    params.SetOnEnd(UnkOptionCallback_l585acc());
    fn_71006f4b0c(navigation, &params, 0);
    fn_7100584590(reinterpret_cast<UnkBombsAttack_l584590*>(self));
}

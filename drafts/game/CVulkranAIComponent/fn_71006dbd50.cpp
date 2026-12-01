// CVulkranAIComponent's unit: the per-frame update. After the base update it rolls a new random value when the
// owner's animation state 0xb toggled, tracks a movement flag, runs down a timer, and drops the dead entries of
// its two reference lists. Names and layouts are placeholders.
#include <cmath>
#include <new>

#include "base/global/CRntVectorReloading.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CFrozenComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkGameManager.h"
#include "types.h"

extern "C" int rand();

static inline f32 Random01() { return (f32)((rand() & 0x7fff) * (1.0 / 32767.0)); }

static inline f32 Lerp(f32 from, f32 to, f32 t) { return from + (to - from) * t; }

// An intrusively counted object: count at +8, the entity it refers to at +0x10; vf_0x10 deletes it.
struct UnkVulkranRef_l6dbd50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
    void* entity;   // 0x10
};

struct UnkVulkranRefPtr_l6dbd50 {
    UnkVulkranRef_l6dbd50* p;

    UnkVulkranRefPtr_l6dbd50(const UnkVulkranRefPtr_l6dbd50& other) : p(nullptr) { *this = other; }

    UnkVulkranRefPtr_l6dbd50& operator=(const UnkVulkranRefPtr_l6dbd50& other) {
        UnkVulkranRef_l6dbd50* held = other.p;
        if (held)
            ++held->ref_count;
        Release();
        p = held;
        return *this;
    }

    ~UnkVulkranRefPtr_l6dbd50() { Release(); }

    void Release() {
        if (UnkVulkranRef_l6dbd50* held = p; held && --held->ref_count == 0)
            held->vf_0x10();
    }

    bool IsDead() const { return !p || !p->entity; }
};

struct UnkVulkranRefList_l6dbd50 : base::global::CRntVectorReloading<UnkVulkranRefPtr_l6dbd50> {
    template <class Pred>
    UnkVulkranRefPtr_l6dbd50* FindIf(UnkVulkranRefPtr_l6dbd50* it, Pred pred) {
        for (; it != data + count; ++it) {
            if (pred(*it))
                break;
        }
        return it;
    }

    // Removes every element the predicate picks, shifting the rest down one at a time.
    template <class Pred>
    void EraseIf(Pred pred) {
        UnkVulkranRefPtr_l6dbd50* it = FindIf(data, pred);
        while (it != data + count) {
            u32 index = it - data;
            if (index < count) {
                data[index].~UnkVulkranRefPtr_l6dbd50();
                for (u64 i = index; i < count - 1; ++i) {
                    new (&data[i]) UnkVulkranRefPtr_l6dbd50(data[i + 1]);
                    data[i + 1].~UnkVulkranRefPtr_l6dbd50();
                }
                --count;
            }
            it = FindIf(data + index, pred);
        }
    }
};

struct UnkVulkranMovement_l6dbd50 {
    u8 pad_0x0[0x971];
    u8 field_0x971;
    u8 pad_0x972[0xa0c - 0x972];
    u8 field_0xa0c;
};

struct UnkVulkranOwner_l6dbd50 {
    u8 pad_0x0[0x218];
    UnkVulkranMovement_l6dbd50* movement;  // 0x218
    UnkTakumakuComponent* animation;       // 0x220
    u8 pad_0x228[0x2c8 - 0x228];
    void* frozen;  // 0x2c8
};

struct UnkVulkranTuning_l6dbd50 {
    u8 pad_0x0[0x50c];
    f32 field_0x50c;
};

struct UnkVulkranRange_l6dbd50 {
    u8 pad_0x0[0xc];
    f32 value;  // 0xc
};

struct UnkVulkranAI_l6dbd50 {
    u8 pad_0x0[0x30];
    UnkVulkranOwner_l6dbd50* owner;  // 0x30
    u8 pad_0x38[0x121e - 0x38];
    bool field_0x121e;
    u8 pad_0x121f[0x14699 - 0x121f];
    bool field_0x14699;
    u8 pad_0x1469a[0x146c8 - 0x1469a];
    UnkVulkranTuning_l6dbd50* tuning;  // 0x146c8
    u8 pad_0x146d0[0x146d8 - 0x146d0];
    f32 timer;           // 0x146d8
    f32 random_value;    // 0x146dc
    u32 range_index;     // 0x146e0
    bool use_ranges;     // 0x146e4
    u8 pad_0x146e5[3];
    UnkVulkranRange_l6dbd50* ranges;  // 0x146e8
    u32 range_count;                  // 0x146f0
    u8 pad_0x146f4[0x14718 - 0x146f4];
    f32 random_min;  // 0x14718
    f32 random_max;  // 0x1471c
    u8 pad_0x14720[0x14732 - 0x14720];
    bool field_0x14732;
    u8 pad_0x14733[0x14738 - 0x14733];
    UnkVulkranRefList_l6dbd50 first;   // 0x14738
    UnkVulkranRefList_l6dbd50 second;  // 0x14760
};
static_assert(__builtin_offsetof(UnkVulkranAI_l6dbd50, tuning) == 0x146c8, "layout");
static_assert(__builtin_offsetof(UnkVulkranAI_l6dbd50, ranges) == 0x146e8, "layout");
static_assert(__builtin_offsetof(UnkVulkranAI_l6dbd50, first) == 0x14738, "layout");

void fn_71006dc258(UnkVulkranAI_l6dbd50* self, f32 dt);
void fn_71006dc528(UnkVulkranAI_l6dbd50* self, f32 dt);

void fn_71006dbd50(UnkVulkranAI_l6dbd50* self, f32 dt) {
    if (fn_7100deabe4(g_unk_7101d47310))
        return;

    UnkTakumakuComponent* animation = self->owner->animation;
    s32 was_active = 0;
    if (animation)
        was_active = fn_7101178e6c(animation, 0xb);
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    animation = self->owner->animation;
    s32 is_active = 0;
    if (animation)
        is_active = fn_7101178e6c(animation, 0xb);

    if (was_active != is_active) {
        f32 lo = -1.0f;
        f32 hi = -1.0f;
        animation = self->owner->animation;
        if (animation && self->use_ranges && fn_7101178e6c(animation, 0xb)) {
            u32 last = self->range_count - 1;
            u32 index = self->range_index < last ? self->range_index : last;
            f32 value = self->ranges[index].value;
            f32 min = self->random_min;
            f32 max = self->random_max;
            // A negative entry means: pick between the limits instead.
            bool use_limits = !(value >= 0.0f);
            lo = use_limits ? min : value;
            hi = use_limits ? max : value;
        }
        self->random_value = Lerp(lo, hi, Random01());
    }

    if (UnkVulkranMovement_l6dbd50* movement = self->owner->movement) {
        bool flag;
        if (fn_71010cc3a4(movement) == 1)
            flag = (movement->field_0xa0c != 0) != (movement->field_0x971 != 0);
        else
            flag = self->field_0x14732;
        self->field_0x14732 = flag;
    }

    fn_71006dc258(self, dt);

    UnkVulkranOwner_l6dbd50* owner = self->owner;
    void* frozen = owner->frozen;
    UnkVulkranMovement_l6dbd50* movement = owner->movement;
    if (self->field_0x121e && !self->field_0x14699) {
        f32 floor = self->tuning->field_0x50c;
        self->timer = std::fmax(floor, self->timer);
    } else {
        bool held = movement ? fn_71010cc3a4(movement) == 4 : false;
        if (frozen)
            held = held || fn_71007f9f20(frozen);
        if (!held && self->timer > 0.001f) {
            self->timer -= dt;
            if (self->timer < 0.001f) {
                self->timer = 0.0f;
                if (self->field_0x14699)
                    self->field_0x14699 = false;
            }
        }
    }

    fn_71006dc528(self, dt);

    self->first.EraseIf([](const UnkVulkranRefPtr_l6dbd50& ref) { return ref.IsDead(); });
    self->second.EraseIf([](const UnkVulkranRefPtr_l6dbd50& ref) { return ref.IsDead(); });
}

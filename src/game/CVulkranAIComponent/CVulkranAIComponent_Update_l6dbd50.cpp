// CVulkranAIComponent's unit: the per-frame update. After the base update it draws a new random value when the
// owner's animation entered or left state 0xb, notes which way the movement is turned, runs down the unburied timer,
// and drops the dead entries of its two lists of references.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <cmath>

#include "base/global/CRntVector.h"
#include "game/CAnimationComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CFrozenComponent.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkGameManager.h"
#include "types.h"

extern "C" int rand();

// An intrusively counted object: count at +8, the entity it refers to at +0x10; vf_0x10 deletes it.
struct UnkVulkranRef_l6dbd50 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    s32 ref_count;  // 0x8
    void* entity;   // 0x10
};

struct UnkVulkranRefPtr_l6dbd50 {
    UnkVulkranRef_l6dbd50* ptr = nullptr;

    UnkVulkranRefPtr_l6dbd50(const UnkVulkranRefPtr_l6dbd50& other) {
        if (other.ptr)
            *this = other;
    }
    ~UnkVulkranRefPtr_l6dbd50() { Release(); }

    UnkVulkranRefPtr_l6dbd50& operator=(const UnkVulkranRefPtr_l6dbd50& other) {
        UnkVulkranRef_l6dbd50* held = other.ptr;
        if (held)
            ++held->ref_count;
        Release();
        ptr = held;
        return *this;
    }

    void Release() {
        if (UnkVulkranRef_l6dbd50* held = ptr) {
            if (--held->ref_count == 0)
                held->vf_0x10();
        }
    }

    bool IsDead() const { return !ptr || !ptr->entity; }
};

struct UnkVulkranRefList_l6dbd50 : base::global::CRntVector<UnkVulkranRefPtr_l6dbd50> {
    // Removes the element, moving the later ones down, and returns the one that takes its place.
    inline UnkVulkranRefPtr_l6dbd50* Erase(UnkVulkranRefPtr_l6dbd50* it) {
        u32 index = it - data;
        if (index < count) {
            data[index].~UnkVulkranRefPtr_l6dbd50();
            for (u32 i = index; i < count - 1; ++i) {
                new (data + i) UnkVulkranRefPtr_l6dbd50(*(data + i + 1));
                (data + i + 1)->~UnkVulkranRefPtr_l6dbd50();
            }
            --count;
        }
        return data + index;
    }

    inline void RemoveDead() {
        UnkVulkranRefPtr_l6dbd50* it = begin();
        while (end() != it) {
            if (it->IsDead())
                it = Erase(it);
            else
                ++it;
        }
    }
};

struct UnkVulkranMovement_l6dbd50 {
    u8 pad_0x0[0x971];
    u8 turned;  // 0x971
    u8 pad_0x972[0xa0c - 0x972];
    u8 inverted;  // 0xa0c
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
    f32 min_time;  // 0x50c
};

struct UnkVulkranStep_l6dbd50 {
    u8 pad_0x0[0xc];
    f32 value;  // 0xc: negative for a random one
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
    f32 timer;         // 0x146d8
    f32 random_value;  // 0x146dc
    u32 step;          // 0x146e0
    bool use_steps;    // 0x146e4
    u8 pad_0x146e5[3];
    UnkVulkranStep_l6dbd50* steps;  // 0x146e8
    u32 step_count;                 // 0x146f0
    u8 pad_0x146f4[0x14718 - 0x146f4];
    f32 random_min;  // 0x14718
    f32 random_max;  // 0x1471c
    u8 pad_0x14720[0x14732 - 0x14720];
    u8 turned;  // 0x14732
    u8 pad_0x14733[0x14738 - 0x14733];
    UnkVulkranRefList_l6dbd50 first;   // 0x14738
    UnkVulkranRefList_l6dbd50 second;  // 0x14760

    u32 IsInState0xb() const { return owner->animation ? fn_7101178e6c(owner->animation, 0xb) : 0; }
};
static_assert(__builtin_offsetof(UnkVulkranAI_l6dbd50, tuning) == 0x146c8, "layout");
static_assert(__builtin_offsetof(UnkVulkranAI_l6dbd50, steps) == 0x146e8, "layout");
static_assert(__builtin_offsetof(UnkVulkranAI_l6dbd50, second) == 0x14760, "layout");

struct UnkVulkranAI_l6dc258;
void fn_71006dc258(UnkVulkranAI_l6dc258* self, f32 dt);
struct UnkVulkranAI_l6dc528;
void fn_71006dc528(UnkVulkranAI_l6dc528* self, f32 dt);

static inline f32 Random01() {
    return static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
}

static inline f32 Lerp(f32 from, f32 to, f32 t) {
    return from + (to - from) * t;
}

void fn_71006dbd50(UnkVulkranAI_l6dbd50* self, f32 dt) {
    if (fn_7100deabe4(g_unk_7101d47310))
        return;

    u32 was_active = self->IsInState0xb();
    fn_7100369c44(reinterpret_cast<UnkSelf_7100369c44*>(self), dt);
    if (was_active != self->IsInState0xb()) {
        f32 min = -1.0f;
        f32 max = -1.0f;
        if (self->owner->animation && self->use_steps && fn_7101178e6c(self->owner->animation, 0xb)) {
            min = self->random_min;
            max = self->random_max;
            u32 last = self->step_count - 1;
            u32 step = self->step < last ? self->step : last;
            f32 value = self->steps[step].value;
            if (value >= 0.0f) {
                min = value;
                max = value;
            }
        }
        self->random_value = Lerp(min, max, Random01());
    }

    if (UnkVulkranMovement_l6dbd50* movement = self->owner->movement) {
        if (fn_71010cc3a4(movement) == 1)
            self->turned = (movement->inverted != 0) ^ (movement->turned != 0);
        else
            self->turned = self->turned != 0;
    }

    fn_71006dc258(reinterpret_cast<UnkVulkranAI_l6dc258*>(self), dt);

    void* frozen = self->owner->frozen;
    UnkVulkranMovement_l6dbd50* movement = self->owner->movement;
    if (self->field_0x121e && !self->field_0x14699) {
        self->timer = std::fmax(self->tuning->min_time, self->timer);
    } else {
        bool held = movement && fn_71010cc3a4(movement) == 4;
        bool may_be_frozen = frozen && !held;
        if (may_be_frozen)
            held |= fn_71007f9f20(frozen);
        if (!held && self->timer > 0.001f) {
            self->timer -= dt;
            if (self->timer < 0.001f) {
                self->timer = 0.0f;
                if (self->field_0x14699)
                    self->field_0x14699 = false;
            }
        }
    }

    fn_71006dc528(reinterpret_cast<UnkVulkranAI_l6dc528*>(self), dt);

    self->first.RemoveDead();
    self->second.RemoveDead();
}

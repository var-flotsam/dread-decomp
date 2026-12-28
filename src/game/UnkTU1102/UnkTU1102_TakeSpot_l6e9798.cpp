// Unit 1102 (tools/tu_map.py; the X parasite AI component): tries to take over the spot `target`: when the
// owner's circle touches it, hands the grab link over to the farthest entry, starts state 4, tells the owner's
// timeline and drops the state's effect; otherwise resets.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CFXComponent.h"
#include "game/UnkActor.h"
#include "game/UnkLavaDropsShape_A2_b71.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2704.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkXParasiteAI.h"
#include "game/UnkXParasiteResult.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCollisionContainer_l864e34;
struct UnkMtx44;
struct UnkShape;
bool fn_7100864e34(UnkCollisionContainer_l864e34* self, u32 mask, UnkShape* shape, const UnkMtx44* xf, void* filter,
                   u32 flags);
void fn_710110e344(void* component, UnkActor* actor);

extern const u64 g_unk_710164a848;  // reached through the GOT

struct UnkXParasiteKeyed_8208 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

struct UnkXParasitePartHandle_8208 {
    u8 pad_0x0[0xb];
    u8 field_0xb;
};

// The component at +0x1b8 of the target.
struct UnkXParasiteSpotLife_l6e9798 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};

// The placement the shape is tested with: the identity.
struct UnkXParasitePlacement_l6e9798 {
    base::math::Matrix44 matrix;

    UnkXParasitePlacement_l6e9798() {
        for (int i = 0; i < 16; i++)
            matrix.m[i] = 0.0f;
        matrix.m[15] = 1.0f;
        matrix.m[10] = 1.0f;
        matrix.m[5] = 1.0f;
        matrix.m[0] = 1.0f;
    }
};

static inline UnkWeakTarget* Inner(WeakHandle* p) { return p ? p->target : nullptr; }

static inline base::math::Vector3 Position(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// The address of a temporary, for the callees that take their argument by pointer.
template <class T>
static inline const T* AddressOf(const T& value) {
    return &value;
}

bool fn_71006e9798(UnkXParasiteAI* self, void* object) {
    UnkActor* target = static_cast<UnkActor*>(object);
    if (target && target->field_0x2a0) {
        void* component = target->field_0x240;
        auto* life = static_cast<UnkXParasiteSpotLife_l6e9798*>(target->field_0x1b8);
        if (!component || (life && life->field_0x70 == 2)) {
            ResetRef(&self->field_0x147b0);
        } else {
            UnkLavaDropsShape_A2_b71 shape(AddressOf(Position(self->owner)), 5.0f);
            if (!fn_7100864e34(reinterpret_cast<UnkCollisionContainer_l864e34*>(target->field_0x2a0), 0x80,
                               reinterpret_cast<UnkShape*>(&shape),
                               reinterpret_cast<const UnkMtx44*>(AddressOf(UnkXParasitePlacement_l6e9798())), nullptr, 0))
                return false;

            fn_7101127c24(reinterpret_cast<CSpawnPointComponent*>(Inner(self->field_0x147b0)),
                          reinterpret_cast<UnkWeakTarget*>(self->owner), false, false, 5, false, nullptr);
            {
                UnkXParasiteResult_b0252 found = XParasiteAI_FindFarthestEntry(self);
                fn_71006eb8cc(reinterpret_cast<base::CountedRef*>(&self->field_0x147b0),
                              reinterpret_cast<const base::CountedRef*>(&found));
            }
            self->field_0x147b8 = false;
            fn_710110e344(component, self->owner);
            if (self->field_0x14720 && self->link && self->link->target) {
                base::math::Vector3 position = Position(target);
                reinterpret_cast<UnkActor*>(self->link->target)->vf_0xd0(&position, true);
            }
            self->field_0x146e4 = 4;
            self->field_0x146fc = 0;
            self->field_0x1470c = 0.7f;
            if (auto* timeline = static_cast<UnkTimelineComponent*>(self->owner->field_0x2e8)) {
                base::reflection::UnkReflTypeIdArg mask;
                mask.id = base::global::timeline::AllLayers().bits;
                fn_7100a2cb7c(timeline, &g_unk_710164a848, &mask.id, false, -1.0f);
            }
            if (self->field_0x14724 != 4) {
                if (void* control = self->owner->field_0x280) {
                    UnkPart* part = fn_7101152b90(static_cast<UnkWorld*>(control), g_unk_717270b910[0]->key);
                    if (part && fn_710114e668(static_cast<UnkObject*>(control),
                                              reinterpret_cast<UnkXParasitePartHandle_8208*>(part)->field_0xb)) {
                        fn_7100146e60(reinterpret_cast<UnkSwitchObject*>(part), false);
                        fn_710115596c(static_cast<UnkRinkaControl_ruc*>(control), part);
                    }
                }
            }
            return true;
        }
    }
    fn_71006e892c(self);
    return false;
}

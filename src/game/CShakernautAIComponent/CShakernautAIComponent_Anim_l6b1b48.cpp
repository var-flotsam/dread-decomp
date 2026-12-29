// CShakernautAIComponent unit (tools/tu_map.py unit 1047): picks the animation to play next. While the
// owner's attack (+0x278) is active, sets the two flags at 0x1488c from the AI component's facing and the
// current animation (kind 0xf4061ff25a2163d6), and returns one of four ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CAttackComponent.h"
#include "game/CShakernautAIComponent.h"
#include "game/UnkShakernautAI_l6a6eac.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

extern const CStrId g_unk_7172706458 __attribute__((visibility("hidden")));
extern const CStrId g_unk_7172706460 __attribute__((visibility("hidden")));
extern const CStrId g_unk_7172706468 __attribute__((visibility("hidden")));
extern const CStrId g_unk_7172706470 __attribute__((visibility("hidden")));

struct UnkShakernautAIComponent_sha : UnkShakernautAI_l6a6eac {};

static inline f32 Dot(const base::math::CVector2D& a, f32 x, f32 y) { return a.x * x + a.y * y; }

CStrId CShakernautAIComponent_SelectIdByFacingAndRecordFlags(UnkShakernautAIComponent_sha* self) {
    if (!fn_7101136308(self->owner->field_0x278))
        return base::global::CStrId::Empty();
    ReflectedObject* ai = static_cast<ReflectedObject*>(self->owner->field_0x240);
    const CClass* cls = ai->refl_GetDynamicClass();
    fn_71006ad0a4();
    UnkShakernautAI_l6a6eac* comp =
        fn_710009d50c(cls, &g_unk_7172706520) ? reinterpret_cast<UnkShakernautAI_l6a6eac*>(ai) : nullptr;
    f32 facing = Dot(comp->facing, 1.0f, 0.0f);
    CStrId current(*fn_7101177ae8(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), 0xf4061ff25a2163d6));
    u64 key = current.data->Key();
    if (facing > 0.0f) {
        self->facing_back = false;
        if (key == 0x7eeb7d2f773a9a6a) {
            self->alt = true;
            return g_unk_7172706468;
        }
        self->alt = false;
        return g_unk_7172706470;
    }
    self->facing_back = true;
    if (key == 0x1f5052c3add9473b) {
        self->alt = true;
        return g_unk_7172706458;
    }
    self->alt = false;
    return g_unk_7172706460;
}

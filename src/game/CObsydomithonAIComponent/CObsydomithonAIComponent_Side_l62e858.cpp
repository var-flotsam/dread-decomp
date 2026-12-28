// CObsydomithonAIComponent's unit: the id for the side of the owner (+0x30) that `other` is on, by the sign
// of the owner's offset from it along the owner's forward axis.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManagerIdTable.h"
#include "types.h"

using base::global::CStrId;

__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f9458;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71726f9450;

struct UnkObsydomithonAI_l62e858 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

static inline base::math::Vector3 ActorPosition(const UnkActor* actor) {
    return base::math::Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

static inline base::math::Vector3 Forward(const base::math::Matrix44& m) {
    return base::math::Vector3(m.m[2], m.m[6], m.m[10]);
}

static inline f32 Dot(const base::math::Vector3& a, const base::math::Vector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline bool ReadModelMatrix(UnkEntity* model, base::math::Matrix44* out) {
    u64 id = GameManagerIdTable().field_0xd60.data->Key();
    return fn_71011735e8(model, &id, out, 0);
}

CStrId fn_710062e858(UnkObsydomithonAI_l62e858* self, UnkActor* other) {
    if (!other)
        return g_empty_str_id;
    UnkActor* owner = self->owner;
    base::math::Vector3 pos = ActorPosition(owner);
    UnkEntity* model = static_cast<UnkEntity*>(owner ? owner->field_0x228 : nullptr);
    base::math::Matrix44 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    if (model) {
        bool found;
        {
            u64 id = GameManagerIdTable().field_0xd60.data->Key();
            found = fn_71011735e8(model, &id, &m, 0);
        }
        if (found)
            pos = base::math::Vector3(m.m[3], m.m[7], m.m[11]);
    }
    const base::math::Vector3 other_pos = ActorPosition(other);
    const base::math::Vector3 offset(pos.x - other_pos.x, pos.y - other_pos.y, pos.z - other_pos.z);
    const base::math::Matrix44& xform = fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    if (Dot(offset, Forward(xform)) > 0.0f)
        return g_unk_71726f9458;
    return g_unk_71726f9450;
}

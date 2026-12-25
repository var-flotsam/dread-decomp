// CBreakableVignetteComponent's unit: restores vignette_disabled (+0x39) from the
// blackboard's scenario section (a flag per entity id), passes its negation to the render manager
// when it is set, and runs fn_7100762f64 when nothing was stored or `bPreventVisibilityOnly` (+0x3b) is set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/CBreakableVignetteComponent.h"
#include "game/CLogicShapeComponent.h"
#include "game/CScenario.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkItemProperties.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU315.h"
#include "types.h"

using base::global::CStrId;

struct UnkEntity_l762cac {
    u8 pad_0x0[0x30];
    u64 id;
};

struct UnkRenderObject_l762cac {
    u8 pad_0x0[0x30];
    u64 key;
};

struct UnkBreakableVignette_l762cac {
    u8 pad_0x0[0x18];
    UnkEntity_l762cac* entity;
    u8 pad_0x20[0x19];
    u8 vignette_disabled;
    u8 pad_0x3a;
    bool bPreventVisibilityOnly;
    u8 pad_0x3c[4];
    UnkRenderObject_l762cac* object;
};

// Each entity's vignette_disabled, keyed by the entity id.
struct UnkDisabledFlags_l762cac {
    u8* values;
    u64* keys;
    u32 count;

    u8* Find(const u64& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i] == key)
                return &values[i];
        return &values[count];
    }
};

struct UnkSectionValues_l762cac {
    base::reflection::UnkReflValue* values;
    u64* ids;
    u32 count;

    base::reflection::UnkReflValue* Find(const u64& id) {
        for (u64 i = 0; i < count; ++i)
            if (ids[i] == id)
                return &values[i];
        return &values[count];
    }
};

static inline const CGameBBPropID& VignettesQualifiedId() {
    CGameBBPropID& qid = ItemQualifiedId(g_unk_71727133c0);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(g_unk_71727133c0), base::global::CStrId::Empty());
    return qid;
}

void fn_7100762cac(UnkBreakableVignette_l762cac* self, CBlackboard* blackboard) {
    CStrId section_id = fn_71011a2fbc(g_unk_7101d47310->field_0x608);
    bool restored = false;
    if (!self->bPreventVisibilityOnly) {
        const CGameBBPropID& qid = VignettesQualifiedId();
        if (CBlackboard::CSection* section = fn_7101047270(blackboard, section_id)) {
            UnkSectionValues_l762cac* values = reinterpret_cast<UnkSectionValues_l762cac*>(&section->data.properties);
            base::reflection::UnkReflValue* v = values->Find(*reinterpret_cast<const u64*>(&qid.id));
            if (v != &values->values[values->count] && v->type) {
                void* p = v->by_reference == 1 || v->type->m_size > 8 ? v->data : v;
                bool ok = fn_710009d50c(v->type, reinterpret_cast<const base::reflection::CType*>(&g_unk_7172735f58));
                if (UnkDisabledFlags_l762cac* flags = ok ? static_cast<UnkDisabledFlags_l762cac*>(p) : nullptr) {
                    u8* it = flags->Find(self->entity->id);
                    if (it != &flags->values[flags->count]) {
                        self->vignette_disabled = *it;
                        restored = true;
                    }
                }
            }
        }
    }
    if (self->vignette_disabled) {
        auto show = reinterpret_cast<u32 (*)(UnkRenderManager*, bool, u64, u32, bool)>(fn_7100219c6c);
        while (show(g_unk_7101d47300, !self->vignette_disabled, self->object->key, 0, false) == 2) {
        }
    }
    if (!restored)
        fn_7100762f64(reinterpret_cast<UnkBreakableVignette_A5_b66*>(self));
}

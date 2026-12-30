// CFXComponent's unit (tools/tu_map.py unit 2712): gets the FX object a description names, places it on the
// owner, adds it to the component under the description's name, sizes it and starts it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CFXComponent.h"
#include "game/UnkCreateComponent_l15439c.h"
#include "game/UnkCreateOwner_l15439c.h"
#include "game/UnkCreateScene_l15439c.h"
#include "game/UnkFXObject_71011a9c2c.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU132.h"
#include "game/UnkTU2739.h"
#include "reflected/ICharClassFXCreateAndLinkEvent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Has the model manager load the FX object at `path` and gives it the component's size.
static inline UnkFXObject_71011a9c2c* NewEffect(UnkCreateComponent_l15439c* self, u32 id, const CFilePathStrId& path) {
    UnkFXObject_71011a9c2c* effect =
        reinterpret_cast<UnkFXObject_71011a9c2c*>(fn_71011a9c2c(ModelManager(), id, &path, self->field_0x40, 1));
    if (effect) {
        effect->vtable->vf_0x90(effect, 0);
        effect->vtable->vf_0x98(effect, 1.0f);
        const f32 s = self->scale;
        const CVector3D scale{s, s, s};
        effect->vtable->vf_0x20(effect, scale);
    }
    return effect;
}

// The id's text, null for the empty id.
static inline const char* TextOrNull(const CStrId& id) {
    return id.data != &g_string_pool->empty ? id.Text() : nullptr;
}

static inline CVector3D Copy(const CVector3D& v) {
    return v;
}

static inline void Place(UnkCreateComponent_l15439c* self, UnkFXObject_71011a9c2c* effect, u32 part, Vector3 offset,
                         Vector3 rotation, const char* anchor) {
    fn_7101154024(self, effect, part, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), anchor);
}

static inline void PlaceAt(UnkCreateComponent_l15439c* self, UnkFXObject_71011a9c2c* effect, u32 part,
                           const CStrId& place, Vector3 offset, Vector3 rotation, const char* anchor) {
    fn_710115217c(self, effect, 0, part, &place, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), const_cast<char*>(anchor));
}

struct UnkPlacedEffectDesc_l153d78;

void fn_7101153d78(UnkCreateComponent_l15439c* self, UnkPlacedEffectDesc_l153d78* desc) {
    auto* event = reinterpret_cast<ICharClassFXCreateAndLinkEvent*>(desc);
    if (self->owner->blocked)
        return;
    const CFilePathStrId& path = event->sPath;
    if (path.data == &g_file_path_pool->empty)
        return;

    UnkFXObject_71011a9c2c* effect = NewEffect(self, static_cast<u32>(event->eType), path);
    if (effect) {
        const Vector3 offset(event->fPositionOffsetX, event->fPositionOffsetY, event->fPositionOffsetZ);
        const Vector3 rotation(event->fAngleOffsetX, event->fAngleOffsetY, event->fAngleOffsetZ);
        if (event->bDropToFloor)  // the target's name is not used
            Place(self, effect, static_cast<u32>(event->eLinkType), offset, rotation,
                  TextOrNull(event->sAdditional));
        else
            PlaceAt(self, effect, static_cast<u32>(event->eLinkType), event->sTarget, offset, rotation,
                    TextOrNull(event->sAdditional));

        const CVector3D scale = Copy({event->fScaleX, event->fScaleY, event->fScaleZ});
        effect->vtable->vf_0x20(effect, scale);
        CFXComponent_AddNamedEffect(reinterpret_cast<UnkRinkaControl_ovb0090*>(self),
                                    reinterpret_cast<UnkFxObject_ovb0041*>(effect),
                                    reinterpret_cast<UnkRinkaEntry_ruc**>(&event->sName), nullptr, 0);

        if (effect->TopByte() == 4 && !effect->field_0x119) {
            void* scene = self->owner->scene_holder->scene;
            if (scene)
                fn_71001457fc(effect, scene, 1);
        }
        effect->vtable->vf_0x40(effect, true);
        effect->vtable->vf_0x118(effect);
        if (event->fLifeTime > 0.0f)
            effect->vtable->vf_0x140(effect, event->fLifeTime);
    }
    self->current = effect;
}

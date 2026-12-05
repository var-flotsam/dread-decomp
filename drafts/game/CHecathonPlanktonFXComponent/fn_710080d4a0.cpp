// CHecathonPlanktonFXComponent (tools/tu_map.py unit 1271): the per-frame update. Fades each of the ten
// emitters' models out or in, hiding a faded-out emitter's points, then fades the shared strip and
// hands its shapes and colours to the strip's model. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "base/math/IsNear.h"
#include "base/math/UnkSegment2D.h"
#include "game/UnkActor.h"
#include "game/UnkModel.h"
#include "game/UnkPlanktonEmitter_l808234.h"
#include "game/UnkPlanktonFX_l808234.h"
#include "game/UnkPlanktonInstance_b44a2.h"
#include "game/UnkRenderManager.h"
#include "game/UnkSceneObject.h"
#include "game/UnkSlots.h"
#include "game/UnkTU252.h"
#include "game/UnkTU253.h"
#include "game/UnkTU315.h"
#include "game/malloc.h"
#include "types.h"

using base::math::CVector3D;
using base::math::CVector4D;
using base::math::UnkVector4D;

// The model's slot table (+0x138): game/UnkModel.h and game/UnkSlots.h name the same object.
static inline UnkSlots* Slots(UnkModel* model) {
    return reinterpret_cast<UnkSlots*>(model->field_0x138);
}

// The strip's model as the scene object it also is (as fn_710080d3a8 takes it).
static inline UnkSceneObject* Scene(UnkModel* model) {
    return reinterpret_cast<UnkSceneObject*>(model);
}

// The actor's position: the translation column of its transform.
static inline CVector3D Position(const UnkActor* actor) {
    return {actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

static inline UnkPlanktonInstance_b44a2* Instance(UnkModel* model) {
    return fn_71001be428(Scene(model)->field_0x130);
}

static void SetWhite(CVector4D& colour) {
    colour.x = 1.0f;
    colour.y = 1.0f;
    colour.z = 1.0f;
    colour.w = 1.0f;
}

// The segment an emitter starts with (game/UnkPlanktonEmitter_l808234.h).
static inline UnkSegment2D* Segment(UnkPlanktonEmitter_l808234& emitter) {
    return reinterpret_cast<UnkSegment2D*>(&emitter.field_0x0);
}

// A segment with no extent (field_0x14 is left unset, as in the original).
static UnkSegment2D EmptySegment() {
    UnkSegment2D segment;
    segment.field_0x10 = -1.0f;
    segment.start = {0.0f, 0.0f};
    segment.end = {0.0f, 0.0f};
    return segment;
}

void fn_710080d4a0(UnkPlanktonFX_l808234* self, f32 dt) {
    for (u32 i = 0; i < 10; ++i) {
        if (self->emitters.At(i).field_0x1c9) {
            self->fadeOutTimer -= dt;
            if (!(self->fadeOutTimer <= 0.0f)) {
                CVector4D colour;
                SetWhite(colour);
                fn_71001c287c(self->emitters.At(i).model->field_0x138, 0, 0, &colour, 1);
                colour.w = self->fadeOutTimer / self->fadeOutTime * 0.05f;
                fn_71001c2764(Slots(self->emitters.At(i).model), 0, 0, &colour, 1, true);
            } else {
                self->fadeOutTimer = self->fadeOutTime;
                self->emitters.At(i).field_0x1c9 = false;
                UnkSegment2D empty = EmptySegment();
                fn_7100125b44(Segment(self->emitters.At(i)), &empty);
                self->emitters.At(i).field_0x1c4 = 0;
                self->emitters.At(i).field_0x1c8 = false;
                self->emitters.At(i).field_0x20 = 0;
                self->emitters.At(i).field_0x24 = 0;
                self->emitters.At(i).field_0x1c4 = 0;
                for (u32 j = 0; j < 17; ++j) {
                    if (self->emitters.At(i).points.At(j).active) {
                        self->emitters.At(i).points.At(j).active = false;
                        self->emitters.At(i).points.At(j).field_0x8 = 0;
                        fn_7100219e58(g_unk_7101d47300, self->emitters.At(i).points.At(j).handle, false);
                    }
                }
            }
        } else if (self->emitters.At(i).field_0x1ca) {
            self->fadeInTimer -= dt;
            if (!(self->fadeInTimer <= 0.0f)) {
                CVector4D colour;
                SetWhite(colour);
                fn_71001c287c(self->emitters.At(i).model->field_0x138, 0, 0, &colour, 1);
                colour.w = (1.0f - self->fadeInTimer / self->fadeInTime) * 0.05f;
                fn_71001c2764(Slots(self->emitters.At(i).model), 0, 0, &colour, 1, true);
            } else {
                self->fadeInTimer = self->fadeInTime;
                self->emitters.At(i).field_0x1ca = false;
                CVector4D colour;
                SetWhite(colour);
                fn_71001c287c(self->emitters.At(i).model->field_0x138, 0, 0, &colour, 1);
                colour.w = 0.05f;
                fn_71001c2764(Slots(self->emitters.At(i).model), 0, 0, &colour, 1, true);
            }
        }
    }

    if (!self->stripActive)
        return;
    self->stripTimer -= dt;
    if (!(self->stripTimer <= 0.0f)) {
        u32 n = self->list_0x1298.count;
        if (n == 0 || !self->model)
            return;
        f32 t = self->stripTimer / self->stripTime;
        f32 alpha = IsNear(t, 1.0f) ? 1.0f : t;
        CVector4D colour = {1.0f, 1.0f - t, 1.0f, alpha};
        self->stripAlpha = alpha;

        base::global::CRntVector<u16> indices(0xf);
        base::global::CRntVector<UnkVector4D> colours(0xf);
        indices.Reserve(n);
        colours.Reserve(n);
        for (u32 k = 0; k < n; ++k) {
            indices.GrowAt(k) = k;
            Assign(*fn_7100149230(&colours, k), colour);
        }

        fn_71001be430(Scene(self->model)->field_0x130, 0, false);
        fn_71001be430(Scene(self->model)->field_0x130, 1, false);
        self->toggle = self->toggle == 0;
        fn_7100148148(Scene(self->model), self->toggle, UnkSceneSpan{self->list_0x1298.data, self->list_0x1298.count},
                      UnkSceneSpan{colours.data, colours.count});
        fn_7100148178(Scene(self->model), self->toggle, UnkSceneSpan{indices.data, indices.count}, true);

        UnkPlanktonInstance_b44a2* instance = Instance(self->model);
        CVector3D ownerPosition = Position(self->owner);
        CVector4D position = {ownerPosition.x, ownerPosition.y, ownerPosition.z, 1.0f};
        Assign(instance->position, position);
        if (instance->positionMaterial)
            *instance->positionMaterial->params = position;

        instance = Instance(self->model);
        CVector4D intensity = {self->intensity, 0.0f, 0.0f, 1.0f};
        Assign(instance->param, intensity);
        if (instance->material)
            *instance->material->params = intensity;

        fn_71001be430(Scene(self->model)->field_0x130, self->toggle, true);
        fn_7100149490(Scene(self->model), true);
        colours.Free();
        indices.Free();
    } else if (self->model) {
        fn_71001be430(Scene(self->model)->field_0x130, 0, false);
        fn_71001be430(Scene(self->model)->field_0x130, 1, false);
        fn_7100149490(Scene(self->model), false);
        self->stripActive = false;
        self->field_0x128a = false;
        self->list_0x1298.count = 0;
    } else {
        self->stripActive = false;
    }
}

// CFXComponent's unit (tools/tu_map.py unit 2712): places an effect at a part of the owner (its own position, its
// model's, a bone's, a given point, what +0x258 or the AI component gives), then drops it on the ground below when
// there is any.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <string.h>

#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "game/CFXComponent.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkMtx44_b46a2.h"
#include "game/UnkSegmentHit_ld5b268.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU253.h"
#include "game/UnkTU365.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkPlaceScene_l154024 {
    u8 pad_0x0[0x38];
    UnkMtx44_b46a2 transform;  // 0x38
    u8 pad_0x78[0x138 - 0x78];
    char* skeleton;  // 0x138
};

struct UnkPlaceModel_l154024 {
    u8 pad_0x0[0x50];
    UnkPlaceScene_l154024* scene;  // 0x50
};

struct UnkPlaceTarget_l154024 {
    u8 pad_0x0[0x54];
    CVector3D position;  // 0x54

    CVector3D GetPosition() const { return position; }
};

struct UnkPlaceComponent_l154024 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

struct UnkPlaceEffect_l154024 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void SetPosition(const CVector3D& position);  // 0x10
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual Vector3 GetPosition();  // 0x28
};

// The segment query's callback object: the closest hit and the segment's origin.
struct UnkGroundQuery_l154024 {
    void** vtable;
    UnkHit_ld5b268 hit;
    bool field_0x50;
    u32 field_0x54;
    CVector3D origin;
    u64 field_0x68;

    explicit UnkGroundQuery_l154024(CVector3D o) {
        vtable = g_unk_7101a20fa8 + 2;
        field_0x50 = false;
        origin = o;
        field_0x68 = 0;
    }
    ~UnkGroundQuery_l154024() { vtable = g_unk_7101a20ed8 + 2; }
};

// The segment fn_7100d5c518 tests: its two ends and the vector between them.
struct UnkGroundSegment_l154024 {
    CVector2D start;
    CVector2D end;
    CVector2D delta;

    // From (x, y) down by `depth`.
    UnkGroundSegment_l154024(f32 x, f32 y, f32 depth) {
        start.x = x;
        start.y = y;
        end.x = x;
        end.y = y - depth;
        delta.x = end.x - start.x;
        delta.y = end.y - start.y;
    }
};

static inline UnkMtx44_b46a2 Identity_l154024() {
    UnkMtx44_b46a2 m = {};
    m.m[15] = 1.0f;
    m.m[10] = 1.0f;
    m.m[5] = 1.0f;
    m.m[0] = 1.0f;
    return m;
}

static inline Vector3 Translation_l154024(const UnkMtx44_b46a2& m) {
    return Vector3(m.m[3], m.m[7], m.m[11]);
}

static inline UnkPlaceScene_l154024* Scene_l154024(UnkActor* owner) {
    UnkPlaceModel_l154024* model = static_cast<UnkPlaceModel_l154024*>(owner->field_0x228);
    return model ? model->scene : nullptr;
}

// The AI component's own place for its effects (slot 0x530).
static inline void AskAI_l154024(void* ai, CVector3D* position, Vector3* rotation, Vector3* scale) {
    typedef void (*Fn)(void*, CVector3D*, Vector3*, Vector3*);
    (*reinterpret_cast<Fn**>(ai))[0x530 / 8](ai, position, rotation, scale);
}

static inline void PlaceAt_l154024(void* self, void* effect, u32 part, Vector3 offset, Vector3 rotation,
                                   const char* anchor) {
    fn_710115217c(self, effect, 0, part, &g_empty_str_id, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), const_cast<char*>(anchor));
}

// Whether the segment hits the tree.
static inline bool Hits_l154024(UnkTree* tree, const UnkGroundSegment_l154024& segment, UnkGroundQuery_l154024* query) {
    return fn_7100d5c518(tree, 9, reinterpret_cast<const UnkBox*>(&segment), query, 2);
}

void fn_7101154024(void* object, void* effect_, u32 part, const CVector3D& offset, const CVector3D& rotation,
                   const char* anchor) {
    UnkPlaceComponent_l154024* self = static_cast<UnkPlaceComponent_l154024*>(object);
    UnkPlaceEffect_l154024* effect = static_cast<UnkPlaceEffect_l154024*>(effect_);
    CVector3D position = g_unk_710164779c;
    Vector3& place = reinterpret_cast<Vector3&>(position);
    if (UnkActor* owner = self->owner) {
        switch (part) {
        case 1:
        case 4:
        case 7:
        case 12:
            place = Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64);
            part = 1;
            break;
        case 3:
        case 6:
        case 8:
        case 9:
            if (anchor) {
                if (UnkPlaceScene_l154024* scene = Scene_l154024(owner)) {
                    UnkMtx44_b46a2 bone = Identity_l154024();
                    u64 key = StringCrc64(anchor, strlen(anchor));
                    if (fn_71001c1694(scene->skeleton, &key, bone.m)) {
                        part = 3;
                        place = Translation_l154024(bone);
                    }
                }
            }
            break;
        case 2:
        case 5:
            if (UnkPlaceScene_l154024* scene = Scene_l154024(owner)) {
                place = Translation_l154024(scene->transform);
                part = 2;
            }
            break;
        case 0:
            place = reinterpret_cast<const Vector3&>(offset);
            break;
        case 10:
            if (UnkPlaceTarget_l154024* target = static_cast<UnkPlaceTarget_l154024*>(owner->field_0x258)) {
                part = 1;
                position = target->GetPosition();
            }
            break;
        case 11:
            if (void* ai = owner->field_0x240) {
                Vector3 ai_rotation(0.0f, 0.0f, 0.0f);
                Vector3 ai_scale(0.0f, 0.0f, 0.0f);
                AskAI_l154024(ai, &position, &ai_rotation, &ai_scale);
            }
            break;
        }
    }
    PlaceAt_l154024(self, effect, part, reinterpret_cast<const Vector3&>(offset),
                    reinterpret_cast<const Vector3&>(rotation), anchor);

    if (g_unk_7101d47310->field_0x608) {
        UnkTree* tree = static_cast<UnkTree*>(g_unk_7101d47310->field_0x608->field_0x820);
        CVector2D start;
        fn_710007b430(&start, &position);
        start.y = start.y + 5.0f;
        UnkGroundQuery_l154024 query(position);
        if (Hits_l154024(tree, UnkGroundSegment_l154024(start.x, start.y, 500.0f), &query)) {
            Vector3 at = effect->GetPosition();
            place = Vector3(at.x, query.hit.point.y, at.z);
            effect->SetPosition(position);
        }
    }
}

// CGroundShockerAIComponent: reads a target position for the owner's child object, hides it when there is
// none, and otherwise moves it there (lifted 5 up) unless it already lies inside its area shape.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAutomperAutomaticIrradiationAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU108.h"
#include "types.h"

// A 2D polygon: its vertices, whether it is closed, and a lazily kept bounding box.
struct UnkShockerPolygon_l5a49c8 {
    base::global::CRntVector<base::math::CVector3D> vertices{7};
    u32 field_0x28 = 0;
    bool closed = false;    // 0x2c
    bool box_dirty = true;  // 0x2d
    f32 box_min_x = 3.4028235e38f;
    f32 box_min_y = 3.4028235e38f;
    f32 box_max_x = -3.4028235e38f;
    f32 box_max_y = -3.4028235e38f;
    u32 field_0x40 = 0;

    ~UnkShockerPolygon_l5a49c8() { vertices.Free(); }
};
static_assert(sizeof(UnkShockerPolygon_l5a49c8) == 0x48, "UnkShockerPolygon_l5a49c8 layout");

// An outer polygon and an inner one.
struct UnkShockerShape_l5a49c8 {
    UnkShockerPolygon_l5a49c8 outer;
    UnkShockerPolygon_l5a49c8 inner;
    u32 field_0x90 = 0;
};

// The time (negative when there is no target) and the target position.
struct UnkShockerTarget_l5a49c8 {
    f32 time;
    base::math::Vector3 position;
};

// A row-major 4x4 transform seen row by row: three axis components and a fourth one.
struct UnkShockerRow_l5a49c8 {
    base::math::CVector3D axis;
    f32 w;
};

struct UnkShockerTransform_l5a49c8 {
    UnkShockerRow_l5a49c8 rows[4];
};

struct UnkGroundShockerAI_l5a49c8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14740 - 0x38];
    UnkShockerTarget_l5a49c8 target;  // 0x14740
};

__attribute__((visibility("hidden"))) extern const char g_unk_710164a07c[];

void fn_71005a4e9c(UnkGroundShockerAI_l5a49c8* self, const char* name, f32* time, base::math::Vector3* position);
char* fn_71007d1a64(char* p0);
bool fn_71007d21f0(char* p0, char* p1);
char* fn_71007d2ce0(char* p0, char* p1);
char* fn_71007d2d64(char* p0);

void fn_71005a49c8(UnkGroundShockerAI_l5a49c8* self) {
    char* marker = fn_71003be154(self->owner);
    if (marker == nullptr) {
        return;
    }
    base::math::CVector2D point;
    UnkShockerTarget_l5a49c8& target = self->target;
    fn_71005a4e9c(self, g_unk_710164a07c, &target.time, &target.position);
    base::math::Vector3 position = target.position;
    if (!(target.time >= 0.0f)) {
        fn_71007d2d64(marker);
        return;
    }

    UnkShockerShape_l5a49c8 shape;
    if (fn_71007d21f0(marker, reinterpret_cast<char*>(&shape))) {
        fn_710007b430(&point, reinterpret_cast<const base::math::CVector3D*>(&position));
        if (fn_7100117aa8(reinterpret_cast<UnkPolygon109*>(&shape), &point, 10.0f)) {
            return;
        }
    }

    // The owner's orientation, with the translation moved to the target (lifted 5 up).
    const UnkShockerTransform_l5a49c8& owner_transform = reinterpret_cast<const UnkShockerTransform_l5a49c8&>(
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38)));
    UnkShockerTransform_l5a49c8 transform;
    transform.rows[0].axis = owner_transform.rows[0].axis;
    transform.rows[0].w = position.x + 0.0f;
    transform.rows[1].axis = owner_transform.rows[1].axis;
    transform.rows[1].w = position.y + 5.0f;
    transform.rows[2].axis = owner_transform.rows[2].axis;
    transform.rows[2].w = position.z + 0.0f;
    transform.rows[3].axis = owner_transform.rows[3].axis;
    transform.rows[3].w = owner_transform.rows[3].w;
    fn_71007d2ce0(marker, reinterpret_cast<char*>(&transform));
    fn_71007d1a64(marker);
}

// CGroundShockerAIComponent: reads the target position for the owner's marker object, hides the marker when
// there is none, and otherwise moves it there (lifted 5 up) unless it already lies near its area shape.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/CAutomperAutomaticIrradiationAttack.h"
#include "game/UnkActor.h"
#include "game/UnkTU108.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// A 2D polygon: its vertices, whether it is closed, and a lazily kept bounding box.
struct UnkShockerPolygon_l5a49c8 {
    base::global::CRntVector<CVector3D> vertices{7};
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

// The distance to the ground (negative when there is none) and the point on it.
struct UnkShockerTarget_l5a49c8 {
    f32 distance;
    base::math::Vector3 position;
};

struct UnkGroundShockerAI_l5a49c8 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14740 - 0x38];
    UnkShockerTarget_l5a49c8 target;  // 0x14740
};

// A transform by rows: the axes' components, then the translation's.
struct UnkShockerRow_l5a49c8 {
    CVector2D side_up;
    f32 forward;
    f32 translation;

    UnkShockerRow_l5a49c8(const UnkShockerRow_l5a49c8& row)
        : side_up(row.side_up), forward(row.forward), translation(row.translation) {}
    UnkShockerRow_l5a49c8(const UnkShockerRow_l5a49c8& axes, f32 translation_)
        : side_up(axes.side_up), forward(axes.forward), translation(translation_) {}
};

struct UnkShockerRows_l5a49c8 {
    UnkShockerRow_l5a49c8 x;
    UnkShockerRow_l5a49c8 y;
    UnkShockerRow_l5a49c8 z;
    UnkShockerRow_l5a49c8 w;

    // `source` with its translation replaced.
    UnkShockerRows_l5a49c8(const UnkShockerRows_l5a49c8& source, const CVector3D& position)
        : x(source.x, position.x), y(source.y, position.y), z(source.z, position.z), w(source.w) {}
};

__attribute__((visibility("hidden"))) extern const CVector3D g_unk_710164a07c;  // the probe's offset from the owner

struct UnkProbeSelf_l5a4e9c;  // the same component, as the ground probe lays it out
bool fn_71005a4e9c(UnkProbeSelf_l5a4e9c* self, const CVector3D* offset, f32* distance, CVector3D* point);
void fn_71007d1a64(char* self);
bool fn_71007d21f0(char* p0, char* p1);
void fn_71007d2ce0(char* self, base::math::Matrix44 m);
void fn_71007d2d64(char* self);

// The position lifted 5 up.
static inline CVector3D Above(const base::math::Vector3& position) {
    CVector3D result;
    result.x = position.x + 0.0f;
    result.y = position.y + 5.0f;
    result.z = position.z + 0.0f;
    return result;
}

void fn_71005a49c8(UnkGroundShockerAI_l5a49c8* self) {
    char* marker = fn_71003be154(self->owner);
    if (marker == nullptr) {
        return;
    }
    UnkShockerTarget_l5a49c8& target = self->target;
    fn_71005a4e9c(reinterpret_cast<UnkProbeSelf_l5a4e9c*>(self), &g_unk_710164a07c, &target.distance,
                  reinterpret_cast<CVector3D*>(&target.position));
    CVector2D point;
    f32 distance = target.distance;
    base::math::Vector3 position = target.position;
    if (!(distance >= 0.0f)) {
        fn_71007d2d64(marker);
        return;
    }

    UnkShockerShape_l5a49c8 shape;
    if (fn_71007d21f0(marker, reinterpret_cast<char*>(&shape))) {
        fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
        if (fn_7100117aa8(reinterpret_cast<UnkPolygon109*>(&shape), &point, 10.0f)) {
            return;
        }
    }

    // The owner's orientation, with the translation moved to the target.
    const base::math::Matrix44& placement =
        fn_710002614c(reinterpret_cast<const base::math::Matrix44*>(self->owner->field_0x38));
    UnkShockerRows_l5a49c8 moved(reinterpret_cast<const UnkShockerRows_l5a49c8&>(placement), Above(position));
    fn_71007d2ce0(marker, reinterpret_cast<const base::math::Matrix44&>(moved));
    fn_71007d1a64(marker);
}

// CCharClassSetRelativeCameraAnimationWithDirectionEvent's unit (tools/tu_map.py unit 1859): the
// animation to play for the actor's facing, the first set direction path (right, left, up, down) the
// actor's forward axis points along, else the base event's.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CFilePathStrId;

struct UnkDirectionEventActor_lbdde54 {
    u8 pad_0x0[0x38];
    Transform xform;  // 0x38
};

struct UnkDirectionEventTarget_lbdde54 {
    UnkDirectionEventActor_lbdde54* actor;
};

struct UnkSetRelativeCameraAnimationWithDirectionEvent_lbdde54 {
    u8 unk_0x0[0x10];
    CFilePathStrId path_0x10;  // the base event's animation
    u8 unk_0x18[0x58];
    CFilePathStrId sAnimationPathLookingRight;  // 0x70
    CFilePathStrId sAnimationPathLookingLeft;   // 0x78
    CFilePathStrId sAnimationPathLookingUp;     // 0x80
    CFilePathStrId sAnimationPathLookingDown;   // 0x88
};

// Whether the path is set and the forward axis lies within the cone around the direction.
inline bool Looks_lbdde54(const CFilePathStrId& path, const base::math::Vector3& forward,
                          const base::math::Vector3& direction) {
    return path.data != &g_file_path_pool->empty &&
           forward.x * direction.x + forward.y * direction.y + forward.z * direction.z >= 0.9f;
}

inline base::math::Vector3 ForwardAxis_lbdde54(const base::math::Matrix44& matrix) {
    base::math::Vector3 axis(matrix.m[2], matrix.m[6], matrix.m[10]);
    return axis;
}

const CFilePathStrId* fn_7100bdde54(UnkSetRelativeCameraAnimationWithDirectionEvent_lbdde54* self,
                                    UnkDirectionEventTarget_lbdde54* target) {
    const base::math::Vector3 forward = ForwardAxis_lbdde54(target->actor->xform.GetMatrix());
    if (Looks_lbdde54(self->sAnimationPathLookingRight, forward, base::math::Vector3(1.0f, 0.0f, 0.0f)))
        return &self->sAnimationPathLookingRight;
    if (Looks_lbdde54(self->sAnimationPathLookingLeft, forward, base::math::Vector3(-1.0f, 0.0f, 0.0f)))
        return &self->sAnimationPathLookingLeft;
    if (Looks_lbdde54(self->sAnimationPathLookingUp, forward, base::math::Vector3(0.0f, 1.0f, 0.0f)))
        return &self->sAnimationPathLookingUp;
    if (Looks_lbdde54(self->sAnimationPathLookingDown, forward, base::math::Vector3(0.0f, -1.0f, 0.0f)))
        return &self->sAnimationPathLookingDown;
    return &self->path_0x10;
}

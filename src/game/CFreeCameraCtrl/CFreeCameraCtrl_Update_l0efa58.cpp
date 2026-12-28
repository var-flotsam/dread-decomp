// CFreeCameraCtrl unit (tools/tu_map.py unit 2694): the free camera's update. It moves the camera along its own axes
// by the frame's input, turns the direction, holds its z at +0x208 over the player's when there is a player, and
// stores the distance to the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkGameManager.h"
#include "game/UnkInputHolder.h"
#include "game/UnkMat4f.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "game/nn/time.h"
#include "types.h"

using base::math::Matrix44;
using base::math::Vector3;

struct UnkPhotoModeCameraCtrl_l9cb740;
struct UnkPureFollowCameraCtrl;

struct UnkGfxFrameSource {
    u8 unk_0x0[0x2c];
    f32 field_0x2c;
    f32 field_0x30;
};

// The object at the input holder's +0x8.
struct UnkHolderInput_l0efa58 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual bool vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50(f32* x, f32* y);
};

struct UnkInputHolder_l0efa58 {
    u8 pad_0x0[0x8];
    UnkHolderInput_l0efa58* field_0x8;
};

// Not the reflected CFreeCameraCtrl: its views are CameraView, whose vectors are copied in another way, and its
// members from 0x1d8 on aren't described.
struct UnkFreeCameraCtrl_l0efa58 {
    u8 pad_0x0[0x38];
    Vector3 view_position;  // 0x38
    u8 pad_0x44[0x68 - 0x44];
    Vector3 position;   // 0x68
    Vector3 direction;  // 0x74
    u8 pad_0x80[0x94 - 0x80];
    f32 target_distance;  // 0x94
    u8 pad_0x98[0x208 - 0x98];
    f32 field_0x208;
    u8 pad_0x20c[0xbf2 - 0x20c];
    bool field_0xbf2;
    bool field_0xbf3;
    f32 field_0xbf4;
    f32 field_0xbf8;
    f32 field_0xbfc;
    f32 field_0xc00;
    f32 field_0xc04;
    f32 field_0xc08;
    bool field_0xc0c;
};
static_assert(__builtin_offsetof(UnkFreeCameraCtrl_l0efa58, field_0xc0c) == 0xc0c, "layout");

void fn_71010ede94(UnkPhotoModeCameraCtrl_l9cb740* self);
f32 fn_71010ee560(UnkPureFollowCameraCtrl* self);

inline UnkHolderInput_l0efa58* HolderInput_l0efa58() {
    if (!g_unk_7101d47340) {
        UnkInputHolder* holder = static_cast<UnkInputHolder*>(AllocateObject(0x48, 0x3f));
        fn_710006cd9c(holder);
        g_unk_7101d47340 = holder;
    }
    return reinterpret_cast<UnkInputHolder_l0efa58*>(g_unk_7101d47340)->field_0x8;
}

// How far a direction points along the depth axis.
inline f32 Depth_l0efa58(const Vector3& v) {
    return fabsf(Dot(v, Vector3(0.0f, 0.0f, -1.0f)));
}

void fn_71010efa58(UnkFreeCameraCtrl_l0efa58* self) {
    fn_71010ede94(reinterpret_cast<UnkPhotoModeCameraCtrl_l9cb740*>(self));

    const f32 dt = g_unk_7101d47328->field_0x30 * 120.0f;
    f32 move;
    f32 rate;
    if (self->field_0xbf2) {
        move = dt * 3.0f;
        rate = dt * 5.0f;
    } else if (self->field_0xbf3) {
        rate = dt * 0.5f;
        move = rate;
    } else if (self->field_0xc08 > 0.0f) {
        move = dt * 0.14f;
        rate = dt * 1.4f;
    } else if (self->field_0xc04 > 0.0f) {
        move = dt * 0.7f;
        rate = dt * 7.0f;
    } else {
        move = dt;
        rate = dt;
    }
    const f32 low = dt * 2664.0f;
    const f32 high = dt * 24000.0f;
    const f32 scaled = move * 8000.0f;
    const f32 speed = scaled <= low ? low : scaled >= high ? high : scaled;

    Vector3 right = Cross(self->direction, Vector3(0.0f, 1.0f, 0.0f));
    right = Normalized(right);
    Vector3 up = Normalized(Cross(right, self->direction));
    Vector3 step = Vector3(0.0f, 0.0f, 0.0f) + right * self->field_0xbf4;
    step = step + (self->field_0xc04 > 0.0f ? self->direction : up) * self->field_0xbf8;
    self->position = self->view_position + Normalized(step) * speed * 0.0025f;

    if (self->field_0xc0c) {
        UnkHolderInput_l0efa58* input = HolderInput_l0efa58();
        if (input && input->vf_0x28()) {
            f32 look_x = 0.0f;
            f32 look_y = 0.0f;
            input->vf_0x50(&look_x, &look_y);
            const f32 scale = self->field_0xbf2 ? 0.2f : self->field_0xbf3 ? 0.01f : 0.05f;
            if (look_x > 0.01f)
                self->direction = fn_710007a320(&self->direction, -(scale * look_x));
            else if (look_x < -0.01f)
                self->direction = fn_710007a320(&self->direction, -(scale * look_x));
            f32 angle = 0.0f;
            if (look_y > 0.01f)
                angle = scale * look_y;
            else if (look_y < -0.01f)
                angle = scale * look_y;
            const Matrix44 turn = fn_710007966c(&right, angle);
            self->direction = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn),
                                                                          &self->direction);
        }
    } else {
        if (fabsf(self->field_0xbfc) > 0.3f) {
            if (self->field_0xbfc > 0.0f)
                self->direction = fn_710007a320(&self->direction, rate * -0.00125f);
            else
                self->direction = fn_710007a320(&self->direction, rate * 0.00125f);
        }
        if (fabsf(self->field_0xc00) > 0.3f) {
            const Vector3 old = self->direction;
            const Matrix44 turn = fn_710007966c(&right, rate * (self->field_0xc00 > 0.0f ? -0.00125f : 0.00125f));
            self->direction = TransformPointByMatrixWithPerspectiveDivide(reinterpret_cast<const UnkMat4f*>(&turn),
                                                                          &self->direction);
            if (!(self->field_0xc04 > 0.0f)) {
                const f32 before = Depth_l0efa58(old);
                const f32 after = Depth_l0efa58(self->direction);
                if (after < 0.3f && after < before)
                    self->direction = old;
            }
        }
    }
    self->direction = Normalized(self->direction);

    const f32 limit = self->field_0x208;
    if (UnkPlayer* player = fn_7100dec788(g_unk_7101d47310)) {
        const Vector3* at = reinterpret_cast<const Vector3*>(fn_7100d7c9f4(player));
        const f32 above = self->position.z - at->z;
        if (above < limit)
            self->position.z = limit + at->z;
        else if (above > self->field_0x208)
            self->position.z = at->z + self->field_0x208;
    }
    self->target_distance = fn_71010ee560(reinterpret_cast<UnkPureFollowCameraCtrl*>(self));
}

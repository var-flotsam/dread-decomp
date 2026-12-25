// Unit 264: aims the vector light pass's camera: the area the light has to cover gives an orthographic
// projection, the light's direction gives the view, and their product becomes the pass's matrix.
// Both matrices are also handed to the camera's mode.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkLightOwner_l1e54e4.h"
#include "game/UnkMat4f.h"
#include "game/UnkPoolBox.h"
#include "game/UnkTU178.h"
#include "game/UnkTU307.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::math::CopyMatrix;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkVec3_197;
struct UnkMatrix44_197 {
    f32 m[16];

    UnkMatrix44_197& operator=(const UnkMatrix44_197& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};
UnkMatrix44_197 fn_71000797b4(const UnkVec3_197* a, const UnkVec3_197* b, const UnkVec3_197* c);
base::math::Matrix44 MakeOrthoProjectionMatrixZeroToOne(f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far);

struct UnkFlipState_b0151;

struct UnkViewMode_l1e5794 {
    u8 pad_0x0[0x20];
    Matrix44 view;        // 0x20
    Matrix44 projection;  // 0x60
    u8 pad_0xa0[0x10];
    bool orthographic;  // 0xb0
};

struct UnkCamera_l1e5794 {
    u8 pad_0x0[0x170];
    UnkViewMode_l1e5794* mode;  // 0x170
};

struct UnkLightFrame_l1e5794 {
    u8 pad_0x0[0x30];
    Vector3 direction;  // 0x30
};

struct UnkLight_l1e5794 {
    u8 pad_0x0[0x78];
    const UnkLightFrame_l1e5794* frame;  // 0x78
};

void fn_7100215dac(UnkPoolBox* self);  // The box's empty constructor.
void fn_71001e5b18(UnkLightOwner_l1e54e4* self, void* data, Vector3* position, f32* near_dist, f32* far_dist,
                   f32* width, f32* height);

// Room for a box that lives as long as the scope.
struct UnkScopedBox_l1e5794 {
    alignas(UnkPoolBox) u8 storage[sizeof(UnkPoolBox)];

    UnkScopedBox_l1e5794() { fn_7100215dac(Get()); }
    ~UnkScopedBox_l1e5794() { fn_7100215e1c(Get()); }
    UnkPoolBox* Get() { return reinterpret_cast<UnkPoolBox*>(storage); }
};

// A matrix that is copied one word at a time.
struct UnkMatrix_l1e5794 : Matrix44 {
    UnkMatrix_l1e5794(const Matrix44& other) { CopyMatrix(this, other); }
    UnkMatrix_l1e5794(const UnkMatrix_l1e5794& other) { CopyMatrix(this, other); }
};

inline const UnkVec3_197* AsVec3_l1e5794(const Vector3& v) {
    return reinterpret_cast<const UnkVec3_197*>(&v);
}

bool fn_71001e5794(UnkLightOwner_l1e54e4* self, void* data) {
    Vector3 position(0.0f, 0.0f, 0.0f);
    self->near_dist = 0.0f;
    self->far_dist = 1.0f;
    UnkViewMode_l1e5794* mode = self->camera->mode;
    mode->orthographic = false;
    const UnkLightFrame_l1e5794* frame = self->light->frame;
    mode->orthographic = true;

    UnkScopedBox_l1e5794 box;
    f32 width;
    f32 height;
    f32 near_dist = self->near_dist;
    f32 far_dist = self->far_dist;
    fn_71001e5b18(self, data, &position, &near_dist, &far_dist, &width, &height);

    Vector3 target;
    Vector3 offset = frame->direction;
    f32 distance = self->near_dist;
    offset.x *= distance;
    offset.y *= distance;
    offset.z *= distance;
    target = Vector3(position.x + offset.x, position.y + offset.y, position.z + offset.z);
    UnkMatrix_l1e5794 view = reinterpret_cast<const Matrix44&>(static_cast<const UnkMatrix44_197&>(
        fn_71000797b4(AsVec3_l1e5794(position), AsVec3_l1e5794(target), AsVec3_l1e5794(Vector3(0.0f, 1.0f, 0.0f)))));
    UnkMatrix_l1e5794 pass_view = view;
    UnkMatrix_l1e5794 projection = MakeOrthoProjectionMatrixZeroToOne(width * -0.5f, width * 0.5f, height * -0.5f,
                                                                      height * 0.5f, near_dist, far_dist);
    UnkMatrix_l1e5794 pass_projection = projection;
    fn_710015bf00(true, reinterpret_cast<UnkFlipState_b0151*>(&pass_projection));
    CopyMatrix(&self->matrix, fn_71000127c8(pass_projection, pass_view));
    fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&self->matrix));
    CopyMatrix(&mode->view, view);
    CopyMatrix(&mode->projection, projection);
    return true;
}

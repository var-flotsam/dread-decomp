// Unit 259 (the graphics system): draws the frame's lights into the lighting target, one pass for each of
// their sixteen groups: a flat quad for the first kind, a cone, a sphere or a capsule around the others.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkCloneHelpers.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "base/tunable/CTunable.h"
#include "engine/UnkGfxResolutionScale.h"
#include "game/SetGraphicsSlotPointer.h"
#include "game/UnkMat4f.h"
#include "game/UnkSphere.h"
#include "game/UnkTU174.h"
#include "game/UnkTU177.h"
#include "game/UnkTU180.h"
#include "game/UnkTU181.h"
#include "game/UnkMatrixArg_l1d54e0.h"
#include "game/UnkTU182.h"
#include "game/UnkTU204.h"
#include "game/UnkTU230.h"
#include "game/UnkTU259.h"
#include "game/UnkTU308.h"
#include "game/UnkTU54.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::global::CStrId;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkVec4f {
    f32 x, y, z, w;
    UnkVec4f() {}
    UnkVec4f(const UnkVec4f& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct UnkLightOwner_l1c7830;
struct UnkView_l1c7830;
struct UnkGfx_l1cef80;
struct UnkLightList_l1cef80;
struct UnkPassSystem_l1cd3a0;
struct UnkProjector_l19f830;
struct UnkUnit180Tables;

UnkVec4f fn_7100078218(const UnkMat4f* m, const UnkVec4f* v);
void fn_7100159530();
void fn_7100159810(s32 value);
void fn_710015a9d0(u32 index, f32 nearDepth, f32 farDepth);
void fn_710015db90(UnkUnit180Tables* self, u32 kind, u64* out, const void* key);
void fn_710015dd00(UnkUniformTables* self, u32 kind, u64 handle, const void* data, u32 maxSize);
void fn_7100160b30(u32 a, u32 color, u32 c);
Matrix44* fn_710019f830(UnkProjector_l19f830* self);

struct UnkLight_l1d54e0;
// The disc a sphere covers on the screen, in pixels.
void fn_71001c6960(const UnkSphere* sphere, const Vector3& eye, const Vector3& dir, UnkMatrixArg_l1d54e0 viewProj,
                   f32 width, f32 height, f32* center, f32* radius);
// The depth ranges of a cone and of a capsule, seen along a direction from a point.
void fn_71001c6fa0(const UnkLight_l1d54e0* light, const Vector3& eye, const Vector3& dir,
                   UnkMatrixArg_l1d54e0 viewProj, f32* outNear, f32* outFar);
void fn_71001c75e0(const UnkLight_l1d54e0* light, const Vector3* eye, const Vector3* dir,
                   UnkMatrixArg_l1d54e0 viewProj, f32* outNear, f32* outFar);
bool fn_71001c7830(UnkLightOwner_l1c7830* owner, UnkView_l1c7830* view);
void fn_71001cd3a0(UnkPassSystem_l1cd3a0* self);
void fn_71001cef80(UnkGfx_l1cef80* self, const UnkLightList_l1cef80* lights);

static inline f32 ToRadians(f32 degrees) {
    return degrees * 3.141592653589793 / 180.0;
}

struct UnkViewport_l1d54e0 {
    u32 x;
    u32 y;
    u32 width;
    u32 height;
    f32 min_depth;
    f32 max_depth;
};

struct UnkLight_l1d54e0 {
    u8 pad_0x0[0x20];
    u32 kind;           // 0x20
    Vector3 position;   // 0x24
    Vector3 direction;  // 0x30
    u8 pad_0x3c[0x7c - 0x3c];
    f32 range_near;   // 0x7c
    f32 range_far;    // 0x80
    f32 angle_inner;  // 0x84
    f32 angle_outer;  // 0x88
    u8 pad_0x8c[0x130 - 0x8c];
    void* shadow_map;        // 0x130
    Matrix44 shadow_matrix;  // 0x138

    // The far end of the range and the outer angle, each kept above the other.
    f32 Range() const { return range_near < range_far ? range_far : range_near + 0.001f; }
    f32 Angle() const { return angle_inner < angle_outer ? angle_outer : angle_inner + 0.001f; }
    // The radius of a cone light's rim, at the far end of its range.
    f32 RimRadius() const { return Range() * tanf(ToRadians(Angle()) * 0.5f); }
};
static_assert(__builtin_offsetof(UnkLight_l1d54e0, shadow_matrix) == 0x138, "layout");

struct UnkLightEntry_l1d54e0 {
    u8 pad_0x0[0x20];
    UnkSphere sphere;  // 0x20
    u8 pad_0x70[0x8];
    UnkLight_l1d54e0* light;  // 0x78
    u8 pad_0x80[0xd8 - 0x80];
    void* projected_texture;  // 0xd8
};
static_assert(__builtin_offsetof(UnkLightEntry_l1d54e0, light) == 0x78, "layout");

struct UnkLightData_l1d54e0 {
    f32 rows[8][4];
};

// The flat quad: two index buffers, the one in use and the vertex layout.
struct UnkQuadMesh_l1d54e0 {
    u8 pad_0x0[0x68];
    void* buffers[2];  // 0x68
    u32 current;       // 0x78
    void* layout;      // 0x80
};

struct UnkMeshPart_l1d54e0 {
    void* layout;  // 0x0
    void* buffer;  // 0x8
    u8 pad_0x10[0x10];
    Vector3 offset;  // 0x20
};

struct UnkMesh_l1d54e0 {
    u8 pad_0x0[0x40];
    UnkMeshPart_l1d54e0** parts;  // 0x40
};

struct UnkView_l1d54e0 {
    u8 pad_0x0[0xa8];
    Vector3 eye;  // 0xa8
    Vector3 dir;  // 0xb4
};

struct UnkGfx_l1d54e0 {
    u8 pad_0x0[0x30];
    UnkView_l1d54e0* view;  // 0x30
    u8 pad_0x38[0x317aa20 - 0x38];
    UnkQuadMesh_l1d54e0* quad;  // 0x317aa20
    u8 pad_0x317aa28[0x317acc8 - 0x317aa28];
    Matrix44 view_matrix;        // 0x317acc8
    Matrix44 projection_matrix;  // 0x317ad08
    u8 pad_0x317ad48[0x317ade8 - 0x317ad48];
    u64 matrix_location;  // 0x317ade8
    u8 pad_0x317adf0[0x317af68 - 0x317adf0];
    UnkUniformTables* tables;  // 0x317af68
    void* program;             // 0x317af70
    u8 pad_0x317af78[0x3183650 - 0x317af78];
    s32 field_0x3183650;
    u8 pad_0x3183654[0x3183700 - 0x3183654];
    UnkMesh_l1d54e0* sphere;   // 0x3183700
    UnkMesh_l1d54e0* cone;     // 0x3183708
    UnkMesh_l1d54e0* capsule;  // 0x3183710
};
static_assert(__builtin_offsetof(UnkGfx_l1d54e0, capsule) == 0x3183710, "layout");

extern UnkRegistry_710014c790* g_unk_710b372d68;
extern u32 g_unk_716e5548d0[16];
extern bool g_unk_7101a1e608;
extern bool g_unk_7101a1e609;
extern bool g_unk_7101a1e60a;
extern bool g_unk_7101a1e60b;
extern UnkLightEntry_l1d54e0* g_unk_716e586940[16][100] __attribute__((visibility("hidden")));
extern UnkLightData_l1d54e0 g_unk_716e55493c[16][100] __attribute__((visibility("hidden")));
// The programs' names: eight for the lights with a shadow, then the same eight without.
extern CStrId g_unk_716e595c20[16] __attribute__((visibility("hidden")));
// The light block's handle, looked up on first use.
extern u64 g_unk_716e595ca0 __attribute__((visibility("hidden")));

static inline void SetIdentity(Matrix44* m) {
    *m = Matrix44{};
    m->m[15] = 1.0f;
    m->m[10] = 1.0f;
    m->m[5] = 1.0f;
    m->m[0] = 1.0f;
}

static inline void SetTranslation(Matrix44* m, f32 x, f32 y, f32 z) {
    m->m[3] = x;
    m->m[7] = y;
    m->m[11] = z;
}

// Drops the matrix's own scale and gives it this one.
static inline void SetScale(Matrix44* m, f32 x, f32 y, f32 z) {
    fn_71000774fc(reinterpret_cast<Transform*>(m));
    base::math::CopyMatrix(m, fn_71000127c8(fn_7100079138(x, y, z), *m));
}

// Turns the matrix along a normalized direction.
inline void FaceAlong_l1d54e0(Matrix44* m, const Vector3& dir) {
    Vector3 up(0.0f, 1.0f, 0.0f);
    if (fabsf(Dot(dir, up)) > 0.9)
        up = Vector3(1.0f, 0.0f, 0.0f);
    UnkMat4f facing = fn_7100079c60(&dir, &up);
    base::math::CopyMatrix(m, reinterpret_cast<const Matrix44&>(facing));
}

struct UnkPoint4_l1d54e0 : UnkVec4f {
    explicit UnkPoint4_l1d54e0(const Vector3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        w = 1.0f;
    }
};

static inline UnkVec4f Project(const UnkMat4f* viewProj, const UnkVec4f& point) {
    return fn_7100078218(viewProj, &point);
}

// The depths of a sphere's nearest and farthest points along a direction, mapped to [0, 1].
inline void SphereDepths_l1d54e0(const UnkSphere& sphere, const Vector3& dir, UnkMatrixArg_l1d54e0 viewProj,
                                f32* outNear, f32* outFar) {
    const f32 radius = sphere.radius;
    const Vector3 reach(radius * dir.x, radius * dir.y, radius * dir.z);
    const Vector3 nearPoint(sphere.pos.x - reach.x, sphere.pos.y - reach.y, sphere.pos.z - reach.z);
    const Vector3 farPoint(reach.x + sphere.pos.x, reach.y + sphere.pos.y, reach.z + sphere.pos.z);
    UnkVec4f nearClip = Project(viewProj.Get(), UnkPoint4_l1d54e0(nearPoint));
    UnkVec4f farClip = Project(viewProj.Get(), UnkPoint4_l1d54e0(farPoint));

    const bool behind = nearClip.z < 0.0f;
    fn_710007b568(reinterpret_cast<base::math::CVector4D*>(&nearClip), nearClip.w);
    fn_710007b568(reinterpret_cast<base::math::CVector4D*>(&farClip), farClip.w);

    *outNear = nearClip.z;
    *outFar = farClip.z * 0.5f + 0.5f;
    const f32 nearDepth = __builtin_fmaxf(*outNear * 0.5f + 0.5f, 0.0f);
    *outNear = behind ? 0.0f : nearDepth;
    const f32 farDepth = *outFar > *outNear ? *outFar : *outNear;
    *outFar = farDepth < 1.0f ? farDepth : 1.0f;
}

// Uploads a size and its inverse.
static inline void SetSize(const UnkGfx_l1d54e0* self, u32 id, f32 width, f32 height, u64* location) {
    if (fn_71001aa0b4(self->program, 1, id, location)) {
        const base::math::UnkVector4D size(width, height, 1.0f / width, 1.0f / height);
        fn_710015e1f0(self->tables, 1, *location, 4, &size.x);
    }
}

// Limits drawing to the square around a disc on the screen.
inline void ClipToDisc_l1d54e0(const f32* center, f32 radius) {
    f32 left = center[0] - radius;
    f32 top = center[1] - radius;
    f32 right = radius + center[0];
    f32 bottom = radius + center[1];
    left *= g_unk_7101a1e75c.y;
    right *= g_unk_7101a1e75c.y;
    top *= g_unk_7101a1e75c.y;
    bottom *= g_unk_7101a1e75c.y;
    const f32 width = right - left;
    const f32 height = bottom - top;
    fn_710015a090((u32)left, (u32)top, (u32)(left >= 0.0f ? width : left + width),
                  (u32)(top >= 0.0f ? height : top + height));
}

void fn_71001d54e0(UnkGfx_l1d54e0* self, void* a, void* b, void** textures, u32 textureCount) {
    const UnkViewport_l1d54e0* viewport = static_cast<const UnkViewport_l1d54e0*>(a);
    if (!self->view)
        return;

    for (u32 i = 0; i < textureCount; i++) {
        SetGraphicsSlotPointer(i, textures[i], 1);
        fn_71001606f0(i, textures[i] != nullptr, 1);
        fn_7100160ab0(i, 0, 1);
        fn_7100160990(i, 0, 1);
    }

    const u32 screenWidth = fn_7100132f80();
    const u32 screenHeight = fn_7100132f90();
    const u32 viewWidth = viewport->width;
    const u32 viewHeight = viewport->height;
    const Matrix44& view = self->view_matrix;
    const Matrix44 viewProj = fn_71000127c8(self->projection_matrix, view);
    fn_7100159490(viewport->x, viewport->y, viewport->width, viewport->height, viewport->min_depth,
                  viewport->max_depth);
    fn_7100159800(0);
    self->field_0x3183650 = -1;
    fn_710015a860(1);
    SetDepthCompareFunc(5);
    fn_710015aa20(0);
    fn_710015ab00(3);
    fn_7100160ab0(0, 1, 1);
    fn_7100160990(0, 1, 1);
    fn_71001cef80(reinterpret_cast<UnkGfx_l1cef80*>(self), static_cast<const UnkLightList_l1cef80*>(b));

    for (u32 group = 0; group < 16; group++) {
        const u32 count = g_unk_716e5548d0[group];
        if (count == 0)
            continue;
        switch (group) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 10:
        case 11:
        case 12:
        case 13:
            if (!g_unk_7101a1e60a)
                continue;
            break;
        case 5:
        case 7:
        case 8:
        case 14:
        case 15:
            if (!g_unk_7101a1e608)
                continue;
            break;
        case 0:
        case 9:
            if (!g_unk_7101a1e609)
                continue;
            break;
        case 6:
            if (!g_unk_7101a1e60b)
                continue;
            break;
        }

        CStrId name;
        fn_710015a3e0(true);
        if (group == 8) {
            fn_710015a680(2);
            fn_710015a500(1, 1);
            fn_710015a090(viewport->x, viewport->y, viewport->width, viewport->height);
        } else {
            fn_710015a680(0);
            fn_710015a500(1, 1);
            fn_710015a090(viewport->x, viewport->y, viewport->width, viewport->height);
        }

        void* buffer = nullptr;
        void* layout = nullptr;
        switch (group) {
        case 0:
        case 9:
            name = group == 0 ? g_unk_716e595c20[6] : g_unk_716e595c20[14];
            buffer = self->quad->buffers[self->quad->current];
            layout = self->quad->layout;
            SetDepthCompareFunc(0);
            fn_710015ab00(3);
            fn_710015a9d0(0, 0.0f, 0.0f);
            break;
        case 1:
        case 10:
            name = group == 1 ? g_unk_716e595c20[2] : g_unk_716e595c20[10];
            layout = self->cone->parts[0]->layout;
            buffer = self->cone->parts[0]->buffer;
            break;
        case 2:
        case 11:
            name = group == 2 ? g_unk_716e595c20[3] : g_unk_716e595c20[11];
            layout = self->cone->parts[0]->layout;
            buffer = self->cone->parts[0]->buffer;
            break;
        case 3:
        case 12:
            name = group == 3 ? g_unk_716e595c20[4] : g_unk_716e595c20[12];
            layout = self->cone->parts[0]->layout;
            buffer = self->cone->parts[0]->buffer;
            break;
        case 4:
        case 13:
            name = group == 4 ? g_unk_716e595c20[5] : g_unk_716e595c20[13];
            layout = self->cone->parts[0]->layout;
            buffer = self->cone->parts[0]->buffer;
            break;
        case 5:
        case 8:
        case 14:
            name = group == 14 ? g_unk_716e595c20[8] : g_unk_716e595c20[0];
            layout = self->sphere->parts[0]->layout;
            buffer = self->sphere->parts[0]->buffer;
            break;
        case 7:
        case 15:
            name = group == 7 ? g_unk_716e595c20[1] : g_unk_716e595c20[9];
            layout = self->sphere->parts[0]->layout;
            buffer = self->sphere->parts[0]->buffer;
            break;
        case 6:
            name = g_unk_716e595c20[7];
            layout = self->capsule->parts[0]->layout;
            buffer = self->capsule->parts[0]->buffer;
            break;
        }

        fn_71001cc608(reinterpret_cast<UnkGraphicsSystem_l1cc608*>(self), fn_7100169be4(g_unk_710b372d68, &name));
        fn_71001cd3a0(reinterpret_cast<UnkPassSystem_l1cd3a0*>(self));
        fn_7100161800(buffer);
        fn_7100154420(layout);

        u64 location;
        SetSize(self, 0xf4, screenWidth, screenHeight, &location);
        SetSize(self, 0x10a, viewWidth, viewHeight, &location);

        for (u32 i = 0; i < count; i++) {
            UnkLightEntry_l1d54e0* entry = g_unk_716e586940[group][i];
            f32 center[2] = {0.0f, 0.0f};
            f32 radius = -1.0f;
            f32 nearDepth = 0.0f;
            f32 farDepth = 1.0f;
            const bool inside = fn_71001c7830(reinterpret_cast<UnkLightOwner_l1c7830*>(entry),
                                              reinterpret_cast<UnkView_l1c7830*>(self->view));
            Vector3 dir = entry->light->direction;
            Matrix44 world;
            SetIdentity(&world);
            Matrix44 rotation;
            SetIdentity(&rotation);

            switch (group) {
            case 1:
            case 2:
            case 3:
            case 4:
            case 10:
            case 11:
            case 12:
            case 13: {
                const f32 rim = entry->light->RimRadius();
                const f32 length = entry->light->Range();
                const Vector3& offset = self->cone->parts[0]->offset;
                SetTranslation(&world, offset.x, offset.y, offset.z);
                SetScale(&world, rim, rim, length);
                dir = Normalized(dir);
                FaceAlong_l1d54e0(&rotation, dir);
                fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&rotation));
                const UnkLight_l1d54e0* light = entry->light;
                SetTranslation(&rotation, light->position.x, light->position.y, light->position.z);
                fn_71001c6fa0(light, self->view->eye, self->view->dir, viewProj, &nearDepth, &farDepth);
                break;
            }
            case 5:
            case 7:
            case 8:
            case 14:
            case 15: {
                const f32 range = entry->light->Range();
                SetScale(&world, range, range, range);
                const UnkLight_l1d54e0* light = entry->light;
                SetTranslation(&rotation, light->position.x, light->position.y, light->position.z);
                UnkSphere sphere;
                fn_710021685c(&sphere);
                // The light's sphere, all but its offset.
                const UnkSphere& bounds = entry->sphere;
                sphere.radius = bounds.radius;
                sphere.pos.x = bounds.pos.x;
                sphere.pos.y = bounds.pos.y;
                sphere.pos.z = bounds.pos.z;
                sphere.field_0x24 = bounds.field_0x24;
                sphere.field_0x28 = bounds.field_0x28;
                sphere.field_0x2c = bounds.field_0x2c;
                sphere.base_radius = bounds.base_radius;
                sphere.radius_fixed = bounds.radius_fixed;
                sphere.cell[0] = bounds.cell[0];
                sphere.cell[1] = bounds.cell[1];
                sphere.cell[2] = bounds.cell[2];
                sphere.field_0x4c = bounds.field_0x4c;
                sphere.field_0x4d = bounds.field_0x4d;
                fn_71001c6960(&sphere, self->view->eye, self->view->dir, viewProj, screenWidth, screenHeight, center,
                              &radius);
                SphereDepths_l1d54e0(sphere, self->view->dir, viewProj, &nearDepth, &farDepth);
                ClipToDisc_l1d54e0(center, radius);
                fn_7100216934(reinterpret_cast<char*>(&sphere));
                break;
            }
            case 6: {
                const f32 range = entry->light->Range();
                const f32 length = (range + Length(entry->light->direction)) * 2.0f;
                const Vector3& offset = self->capsule->parts[0]->offset;
                SetTranslation(&world, offset.x, offset.y, offset.z);
                SetScale(&world, range, range, length);
                dir = Normalized(dir);
                FaceAlong_l1d54e0(&rotation, dir);
                fn_7100077bbc(reinterpret_cast<UnkMat4f*>(&rotation));
                const UnkLight_l1d54e0* light = entry->light;
                SetTranslation(&rotation, light->position.x, light->position.y, light->position.z);
                fn_71001c75e0(light, &self->view->eye, &self->view->dir, viewProj, &nearDepth, &farDepth);
                break;
            }
            }

            if (!g_unk_716e595ca0)
                fn_710015db90(reinterpret_cast<UnkUnit180Tables*>(self->tables), 1, &g_unk_716e595ca0,
                              "PS_RAWCB_LIGHT");
            fn_710015dd00(self->tables, 1, g_unk_716e595ca0, &g_unk_716e55493c[group][i],
                          sizeof(UnkLightData_l1d54e0));

            switch (group) {
            case 2:
            case 4:
            case 11:
            case 13:
                SetGraphicsSlotPointer(5, entry->projected_texture, 1);
                fn_71001606f0(5, true, 1);
                fn_7100160810(5, 2, 1);
                fn_7100160890(5, 2, 1);
                fn_7100160990(5, 2, 1);
                fn_7100160ab0(5, 2, 1);
                fn_7100160d50(5, 2, 1);
                if (fn_71001aa0b4(self->program, 1, 0x70, &location)) {
                    const Matrix44* projection =
                        fn_710019f830(reinterpret_cast<UnkProjector_l19f830*>(entry->light));
                    fn_710015e4b0(self->tables, 1, location, 4, 1, projection, 1);
                }
                break;
            }

            UnkLight_l1d54e0* light = entry->light;
            if (light->shadow_map && fn_71001aa0b4(self->program, 1, 0x68, &location)) {
                fn_710015e4b0(self->tables, 1, location, 4, 1, &light->shadow_matrix, 1);
                fn_71001606f0(8, true, 1);
                SetGraphicsSlotPointer(8, light->shadow_map, 1);
                s32 mode;
                u32 border;
                switch (light->kind) {
                case 3:
                    mode = 0;
                    border = 0xffffffff;
                    break;
                case 1:
                    mode = 1;
                    border = 0;
                    break;
                default:
                    mode = 1;
                    border = 0xffffffff;
                    break;
                }
                fn_7100160810(8, mode, 1);
                fn_7100160890(8, mode, 1);
                fn_7100160910(8, mode, 1);
                fn_7100160b30(8, border, 1);
                fn_7100160990(8, 2, 1);
                fn_7100160ab0(8, 2, 1);
                fn_7100160d50(8, 2, 1);
                fn_7100160cf0(8, 4, 1);
            } else {
                fn_71001606f0(8, false, 1);
                SetGraphicsSlotPointer(8, nullptr, 1);
            }

            if (group != 0 && group != 9) {
                if (inside) {
                    fn_710015ab00(2);
                    SetDepthCompareFunc(6);
                    fn_710015a9d0(1, 0.0f, farDepth);
                } else {
                    fn_710015ab00(3);
                    SetDepthCompareFunc(5);
                    fn_710015a9d0(1, nearDepth, farDepth);
                }
            }

            if (fn_7100159c80()) {
                if (self->matrix_location) {
                    base::math::CopyMatrix(&rotation, fn_71000127c8(rotation, world));
                    fn_710015e4b0(self->tables, 0, self->matrix_location, 4, 1, &rotation, 1);
                }
                DrawIndexedFromCurrentState(0, -1);
            }
        }
    }

    fn_710015a9d0(0, 0.0f, 1.0f);
    fn_7100159810(0);
    fn_7100159530();
    fn_71001cb604(reinterpret_cast<UnkRenderTargetA1*>(self), 0, nullptr, nullptr, nullptr, nullptr);
}

#pragma once

// UnkTU275: functions and globals of this translation unit that other files use (tools/tu_map.py unit 275,
// 0x71001f4dcc-0x71001f84ec). One declaration per function: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CRntVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "types.h"

struct UnkMarkerShape_lab8b88;

void fn_71001f7388(void* obj, bool flag);
extern void* g_unk_7101a1f218[];
void fn_71001f751c(UnkMarkerShape_lab8b88* shape, f32 size, f32 scale, f32 limit);

// A ribbon trail: the points its owner has passed, each with the distance travelled when it was dropped,
// and the settings for the strip of vertex pairs built from them. fn_71001f751c sets it up, fn_71001f530c
// rebuilds the strip each frame.
struct UnkTrailPoint275 {
    f32 distance;
    base::math::Vector3 position;

    UnkTrailPoint275() : distance(0.0f), position(0.0f, 0.0f, 0.0f) {}
    UnkTrailPoint275(f32 distance_, const base::math::Vector3& position_) : distance(distance_), position(position_) {}
    UnkTrailPoint275(const UnkTrailPoint275& other) : distance(other.distance), position(other.position) {}
};
static_assert(sizeof(UnkTrailPoint275) == 0x10, "UnkTrailPoint275 layout");

// The unit's out-of-line GrowAt for the trail's points (src/game/UnkTU275/UnkTU275_GrowAt_ovb0262.cpp).
struct UnkWords_ovb0262r;
UnkWords_ovb0262r* fn_71001f7f78(base::global::CRntVector<UnkWords_ovb0262r>* self, u32 index);

inline UnkTrailPoint275& TrailPointAt275(base::global::CRntVector<UnkTrailPoint275>& points, u32 index) {
    return *reinterpret_cast<UnkTrailPoint275*>(
        fn_71001f7f78(reinterpret_cast<base::global::CRntVector<UnkWords_ovb0262r>*>(&points), index));
}

// The trail's points. Append grows like CRntVector::PushBackCopy, its hang included.
struct UnkTrailPoints275 : base::global::CRntVector<UnkTrailPoint275> {
    inline void Append(const UnkTrailPoint275& point) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = GrownCapacity(n);
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) UnkTrailPoint275(point);
        ++count;
    }
};

struct UnkTrailState275 {
    u8 pad_0x0[0x48];
    s32 mode;  // 0x48
};

struct UnkTrailModel275 {
    u8 pad_0x0[0xe8];
    UnkTrailState275* state;  // 0xe8
};

struct UnkTrail275 {
    u8 pad_0x0[0x18];
    f32 transform[3][4];  // 0x18, the translation in the last column
    u8 pad_0x48[0xc0];
    UnkTrailModel275* model;  // 0x108
    UnkTrailPoints275 points;  // 0x110
    base::color::CColor4F color;  // 0x138
    u32 layer;  // 0x148, the one of the model's two buffers to fill next
    u32 max_points;  // 0x14c
    f32 length;  // 0x150
    f32 width;  // 0x154
    f32 spacing;  // 0x158
    u8 pad_0x15c[0x1c];
    f32 texture_length;  // 0x178
    f32 travelled;  // 0x17c
    u8 pad_0x180[4];
    bool tiled;  // 0x184
    u8 pad_0x185[3];
    f32 facing;  // 0x188

    base::math::Vector3 Position() const {
        return base::math::Vector3(transform[0][3], transform[1][3], transform[2][3]);
    }
};
static_assert(__builtin_offsetof(UnkTrail275, points) == 0x110, "UnkTrail275 layout");
static_assert(__builtin_offsetof(UnkTrail275, facing) == 0x188, "UnkTrail275 layout");

// A two-float texture coordinate, copied component by component.
struct UnkTexCoord275 {
    f32 u;
    f32 v;

    UnkTexCoord275(f32 u_, f32 v_) : u(u_), v(v_) {}
    UnkTexCoord275(const UnkTexCoord275& other) : u(other.u), v(other.v) {}
};

// The unit's (0, 0) texture coordinate: the shared two-float zero vector.
inline const UnkTexCoord275& TexCoordOrigin275() {
    return reinterpret_cast<const UnkTexCoord275&>(g_unk_7101647778);
}

// A local array: room for `capacity` elements from the start, freed when it goes out of scope.
template <class T>
struct UnkScopedVector275 : base::global::CRntVector<T> {
    explicit UnkScopedVector275(u32 capacity_, u32 flags_ = 0xf) : base::global::CRntVector<T>(flags_) {
        if (capacity_ != 0) {
            this->data = static_cast<T*>(this->allocator->Allocate((u64)capacity_ * sizeof(T), 8, flags_));
            this->capacity = capacity_;
        }
    }
    ~UnkScopedVector275() { this->Free(); }
};

struct UnkSceneObjectSub;
struct UnkSceneSpan;
// Fills buffer `index` of the model with the vertices, their colours and texture
// coordinates, and the indices (none for a strip). Not defined by hand.
void fn_71001bf158(UnkSceneObjectSub* model, u32 index, u32 primitive, const UnkSceneSpan& vertices,
                   const UnkSceneSpan& colors, const UnkSceneSpan& texcoords, const UnkSceneSpan& indices);

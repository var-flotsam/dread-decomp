// Unit 2566 (CMinimapManager::CTunableMinimapManager): the minimap's view rectangle: the camera's
// position (less the map's offset unless it is kept) with the screen-scaled view size around it; the
// rectangle saved last when the timer's state differs from `flag`, and a new one saved when neither is
// set.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkMinimapVec3.h"
#include "game/UnkSceneObject.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU39.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;

// The owner and the types it holds, as src/game/CMinimapManager.cpp defines them.
struct UnkMinimapVec2 {
    f32 x;
    f32 y;
    UnkMinimapVec2() {}
    UnkMinimapVec2(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkMinimapVec2(const UnkMinimapVec2& o) {
        ((a_u32*)this)[0] = ((const a_u32*)&o)[0];
        ((a_u32*)this)[1] = ((const a_u32*)&o)[1];
    }
};

struct UnkMinimapIconDef {
    u8 unk_0x0[0xb0];
    bool sized_by_box;
    bool alt_scale;
    u8 unk_0xb2[0x2];
    f32 margins[4];
};

struct UnkMinimapItem;
struct UnkMinimapMap;
struct UnkMinimapMarker_CMinimapManager;
struct UnkMinimapRef;
struct UnkMinimapRegion;
struct UnkMinimapViewport;

using UnkMinimapCamera = UnkSceneObject;
using UnkMinimapCameraSub = UnkSceneObjectSub;

template <class T>
struct UnkMinimapPtrVector {
    T** data;
    u32 count;
    u8 unk_0xc[0x1c];

    T* const* begin() const { return data; }
    T* const* end() const { return data + count; }
};
using UnkMinimapItemList = UnkMinimapPtrVector<UnkMinimapItem>;

template <class T>
struct UnkMinimapArray {
    T* data;
    u64 field_0x8;
    u32 count;

    T* begin() const { return data; }
    T* end() const { return data + count; }
};

struct UnkMinimapOwner {
    u8 unk_0x0[0x68];
    UnkMinimapMap* map;
    u8 unk_0x70[0x34];
    UnkMinimapVec2 screen_pos;  // the map's place on screen, -1 to 1
    UnkMinimapVec2 size;
    f32 field_0xb4;
    f32 field_0xb8;
    f32 zoom;
    u8 unk_0xc0[0xc];
    bool field_0xcc;
    u8 unk_0xcd[0x43];
    base::global::CStrId field_0x110;  // an area's id: the camera follows the player while it is the current one
    u8 field_0x118[0xd63d30 - 0x118];
    UnkMinimapRect view;
    u8 unk_0xd63d40[0x10];
    UnkMinimapVec2 offset;
    u8 unk_0xd63d58[0x20];
    UnkMinimapVec3 camera_pos;
    u8 unk_0xd63d84[0xc];
    u8 timer_0xd63d90[0xb0];
    u8 timer[0x100];
    UnkMinimapRef* field_0xd63f40;
    UnkMinimapCamera* camera;
    UnkMinimapViewport* viewport;
    u8 unk_0xd63f58[0x48];
    UnkMinimapCamera* pass_objects[2];
    u8 unk_0xd63fb0[0x1c];
    u32 pass_layer;
    u8 unk_0xd63fd0[0x1f0];
    f32 field_0xd641c0;
    u8 unk_0xd641c4[0x1c];
    UnkMinimapPtrVector<UnkMinimapMarker_CMinimapManager> markers;
    u8 unk_0xd64208[0xc0];
    base::global::CRntVector<base::global::CStrId> hidden_kinds;
    u8 unk_0xd642f0[0x28];
    UnkMinimapItemList pass_items[2];
    u8 unk_0xd64368[0x50];
    UnkMinimapArray<UnkMinimapRegion> regions;
    u8 unk_0xd643d0[0x14];
    f32 scale;
    f32 alt_scale;

    const f32* Scale(const UnkMinimapIconDef* icon) const {
        return icon->alt_scale ? &alt_scale : &scale;
    }
};
static_assert(__builtin_offsetof(UnkMinimapOwner, offset) == 0xd63d50, "UnkMinimapOwner layout");
static_assert(__builtin_offsetof(UnkMinimapOwner, unk_0xd641c4) == 0xd641c4, "UnkMinimapOwner layout");

bool fn_71001bb54c(UnkMinimapCameraSub* sub, UnkMinimapVec2* size);

extern const u32 g_unk_7101648bb8;  // the screen's width and height in pixels
extern const u32 g_unk_7101648bbc;

// Members of the owner its definition leaves as bytes: the view saved last (+0xd63d58), whether the
// offset is kept (+0xd641c6) and the view size the saved view is made with (+0xd641c8).
static inline UnkMinimapRect& SavedView(UnkMinimapOwner* self) {
    return *reinterpret_cast<UnkMinimapRect*>(self->unk_0xd63d58);
}
static inline bool KeepOffset(const UnkMinimapOwner* self) {
    return self->unk_0xd641c4[2];
}
static inline const UnkMinimapVec2& SavedSize(const UnkMinimapOwner* self) {
    return *reinterpret_cast<const UnkMinimapVec2*>(&self->unk_0xd641c4[4]);
}

UnkMinimapRect fn_7100e948b4(UnkMinimapOwner* self, bool flag) {
    if (fn_710002fb70(self->timer) != flag)
        return SavedView(self);

    UnkMinimapVec2 size(0.0f, 0.0f);
    fn_71001bb54c(self->camera->field_0x130, &size);
    UnkMinimapVec2 extent(size.x * self->size.x, size.y * self->size.y);
    f32 width = extent.x / g_unk_7101648bb8;
    f32 height = extent.y / g_unk_7101648bbc;

    CVector2D center;
    base::math::Vector3 position = fn_7100206154(reinterpret_cast<UnkXformNode*>(self->camera->field_0x20));
    fn_710007b430(&center, reinterpret_cast<const CVector3D*>(&position));
    if (!flag) {
        center.x -= self->offset.x;
        center.y -= self->offset.y;
        if (KeepOffset(self)) {
            center.x += self->offset.x;
            center.y += self->offset.y;
        }
    }
    UnkMinimapRect view(center.x - width * 0.5f, center.y - height * 0.5f, center.x + width * 0.5f,
                        center.y + height * 0.5f);

    if (!flag && !fn_710002fb70(self->timer)) {
        f32 halfWidth = size.x * SavedSize(self).x / g_unk_7101648bb8 * 0.5f;
        f32 halfHeight = size.y * SavedSize(self).y / g_unk_7101648bbc * 0.5f;
        SavedView(self) = UnkMinimapRect(center.x - halfWidth, center.y - halfHeight, center.x + halfWidth,
                                         center.y + halfHeight);
    }
    return view;
}

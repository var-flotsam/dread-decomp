// CCharClassLockOnMissileMovement's unit: creates the lock-on marker at +0x858 when there is none, places it
// on the owner, and sets it up from the movement's tunable (size, colour, visibility). Names and layouts are
// placeholders.
#include "base/color/CColor4F.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkMatrix44_7100078c9c.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU252.h"
#include "game/UnkTU54.h"
#include "types.h"

using base::global::CStrId;

struct UnkSceneObject_lab9458;
using UnkSceneMap_lab9458 = base::global::CRntDictionary<u8*, UnkSceneObject_lab9458*>;
namespace base::core {
class CAsset;
}
u8* fn_7100ab9458(UnkSceneMap_lab9458* map, base::core::CAsset* resource, UnkSceneObject_lab9458** out,
                  const CStrId* name);

struct UnkSwitchObject116;
struct UnkSwitchObject116_ovb0168;
struct UnkLinkSource116_ovb0168;
void fn_7100140f00(UnkSwitchObject116_ovb0168* self, UnkLinkSource116_ovb0168* source, void* extra, u32 flag, u32 mode);
void fn_7100140e4c(UnkSwitchObject116* self, bool enable);
void fn_7100140eac(UnkSwitchObject116* self, bool enable);

struct UnkMarkerShape_lab8b88;
void fn_71001f751c(UnkMarkerShape_lab8b88* shape, f32 size, f32 scale, f32 limit);

struct UnkTunable;
extern UnkTunable g_unk_7172754868;
extern const u64 g_unk_7172754a68[] __attribute__((visibility("hidden")));

struct UnkLockOnTunable_lab8b88 {
    u8 pad_0x0[0x24];
    f32 r;  // 0x24
    f32 g;  // 0x28
    f32 b;  // 0x2c
    u8 pad_0x30[0x28];
    f32 field_0x58;
    f32 field_0x5c;
    f32 field_0x60;
    u8 pad_0x64[1];
    bool field_0x65;
};
static_assert(__builtin_offsetof(UnkLockOnTunable_lab8b88, field_0x65) == 0x65, "layout");

struct UnkMarkerMode_lab8b88 {
    u8 pad_0x0[0x48];
    u32 mode;  // 0x48
};

struct UnkMarkerSub_lab8b88 {
    u8 pad_0x0[0xe8];
    UnkMarkerMode_lab8b88* field_0xe8;
};

struct UnkMarker_lab8b88 {
    u8 pad_0x0[0x8];
    u8 node[0x20];  // 0x8, the node the render manager takes
    u8 shape[0x108];  // 0x28
    UnkMarkerSub_lab8b88* field_0x130;
    u8 pad_0x138[0x28];
    base::color::CColor4F color;  // 0x160
    u8 pad_0x170[0x3c];
    bool field_0x1ac;

    void SetColor(const base::color::CColor4F& c) { color = c; }
    void SetVisible(bool visible) { field_0x1ac = visible; }
};
static_assert(__builtin_offsetof(UnkMarker_lab8b88, field_0x1ac) == 0x1ac, "layout");

struct UnkOwner_lab8b88 {
    u8 pad_0x0[0x10];
    u8 link[8];  // 0x10
};

struct UnkLockOnMovement_lab8b88 {
    u8 pad_0x0[0x30];
    UnkOwner_lab8b88* owner;  // 0x30
    u8 pad_0x38[0x820];
    UnkMarker_lab8b88* marker;  // 0x858
};
static_assert(__builtin_offsetof(UnkLockOnMovement_lab8b88, marker) == 0x858, "layout");

inline f32 NonNegative(const f32& v) { return !(v <= 0.0f) ? v : 0.0f; }

void fn_7100ab8b88(char* object) {
    UnkLockOnMovement_lab8b88* self = reinterpret_cast<UnkLockOnMovement_lab8b88*>(object);
    if (self->marker)
        return;
    {
        UnkRenderManager* manager = g_unk_7101d47300;
        UnkMarker_lab8b88* marker = nullptr;
        fn_7100ab9458(reinterpret_cast<UnkSceneMap_lab9458*>(manager->field_0x218), nullptr,
                      reinterpret_cast<UnkSceneObject_lab9458**>(&marker), &CStrId::Empty());
        fn_7100219ae0(manager, marker ? reinterpret_cast<UnkSceneNode*>(marker->node) : nullptr, 0);
        self->marker = marker;
    }
    if (!self->marker)
        return;

    const UnkLockOnTunable_lab8b88* tunable = reinterpret_cast<UnkLockOnTunable_lab8b88*>(&g_unk_7172754868);
    UnkMatrix44_7100078c9c xf = BuildTranslationMatrixFromVec3(base::math::Vector3(0.0f, tunable->field_0x5c, 0.0f));
    UnkOwner_lab8b88* owner = self->owner;
    fn_7100140f00(reinterpret_cast<UnkSwitchObject116_ovb0168*>(self->marker),
                  owner ? reinterpret_cast<UnkLinkSource116_ovb0168*>(owner->link) : nullptr, &xf, 1, -1);
    fn_7100140e4c(reinterpret_cast<UnkSwitchObject116*>(self->marker), true);
    f32 size = tunable->field_0x60;
    fn_71001f751c(reinterpret_cast<UnkMarkerShape_lab8b88*>(self->marker->shape), !(size < 2.0f) ? size : 2.0f,
                  tunable->field_0x58, 10.0f);
    fn_71001be020(reinterpret_cast<UnkSceneObjectSub*>(self->marker->field_0x130), g_unk_7172754a68);
    fn_71001beee4(reinterpret_cast<UnkSceneObjectSub*>(self->marker->field_0x130), true);
    fn_7100140eac(reinterpret_cast<UnkSwitchObject116*>(self->marker), true);
    UnkMarker_lab8b88* marker = self->marker;
    base::color::CColor4F color;
    color.r = NonNegative(tunable->r);
    color.g = NonNegative(tunable->g);
    color.b = NonNegative(tunable->b);
    color.a = 1.0f;
    marker->SetColor(color);
    self->marker->field_0x130->field_0xe8->mode = 4;
    self->marker->SetVisible(true);
    self->marker->SetVisible(tunable->field_0x65);
}

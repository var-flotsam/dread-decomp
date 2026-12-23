// Unit 2566 (CMinimapManager::CTunableMinimapManager): adds or removes a key in the minimap's key list; when that
// changes the list's state, saves or restores the view and re-sets the map material on the three scene objects.
// Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/tunable/CTunable.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU252.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkMinimapOwner;
void fn_7100e96c60(UnkMinimapOwner* self);
// The same function as it is called here: with the id of the scenario to show.
using UnkShowScenarioFn_le96824 = void (*)(UnkMinimapOwner*, const CStrId*);

// A rectangle, copied side by side.
struct UnkRect_le96824 {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    UnkRect_le96824(f32 x_, f32 y_, f32 width_, f32 height_) : x(x_), y(y_), width(width_), height(height_) {}
    UnkRect_le96824& operator=(const UnkRect_le96824& other) {
        x = other.x;
        y = other.y;
        width = other.width;
        height = other.height;
        return *this;
    }
};

// The minimap's view settings.
struct UnkMinimapView_le96824 {
    base::math::CVector3D position;
    UnkRect_le96824 rect;  // 0xc
    f32 field_0x1c;
    f32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    bool field_0x34;
};

struct UnkMinimapMaterial_le96824 {
    CStrId name;
    CFilePathStrId path;
};

struct UnkMinimapDef_le96824 {
    u8 pad_0x0[0x60];
    UnkMinimapMaterial_le96824 material_a;  // 0x60
    u8 pad_0x70[8];
    UnkMinimapMaterial_le96824 material_b;  // 0x78
};

struct UnkMinimapObject_le96824 {
    u8 pad_0x0[0x130];
    UnkSceneObjectSub* sub;  // 0x130
};

// The objects the minimap draws with, and the view's default for +0x24.
struct UnkMinimapScenes_le96824 {
    UnkMinimapObject_le96824* objects[3];
    u8 pad_0x18[0x7b8 - 0x18];
    u32 field_0x7b8;
};

struct UnkMinimapSelf_le96824 {
    u8 pad_0x0[0x60];
    UnkMinimapDef_le96824* def;  // 0x60
    u8 pad_0x68[0x30];
    UnkMinimapView_le96824 view;        // 0x98
    UnkMinimapView_le96824 saved_view;  // 0xd0
    u8 pad_0x108[8];
    base::global::StringPoolEntry* field_0x110;
    u8 pad_0x118[0xd63e40 - 0x118];
    u8 keys[0x158];                        // 0xd63e40
    UnkMinimapScenes_le96824 scenes;       // 0xd63f98
};

void fn_7100e96824(UnkMinimapSelf_le96824* self, bool add, CStrId* key) {
    UnkGuiKeyList* keys = reinterpret_cast<UnkGuiKeyList*>(&self->keys);
    bool was = fn_710002fb70(keys);
    if (add)
        fn_710002fd10(keys, key);
    else
        fn_710002ffb4(keys, key);
    bool now = fn_710002fb70(keys);
    if (was == now)
        return;
    UnkMinimapScenes_le96824& scenes = self->scenes;
    if (now) {
        self->saved_view = self->view;
        self->view.rect = UnkRect_le96824(0.0f, 0.0f, 1280.0f, 720.0f);
        self->view.field_0x1c = fn_7100132fc0() / 1280.0f;
        self->view.field_0x20 = 1.0f;
        self->view.field_0x24 = scenes.field_0x7b8;
    } else {
        const CStrId* current = fn_7100de9bf8(g_unk_7101d47310);
        if (self->field_0x110 != current->data)
            reinterpret_cast<UnkShowScenarioFn_le96824>(fn_7100e96c60)(reinterpret_cast<UnkMinimapOwner*>(self),
                                                                       fn_7100de9bf8(g_unk_7101d47310));
        self->view = self->saved_view;
    }
    {
        UnkMinimapObject_le96824* object = scenes.objects[0];
        UnkMinimapMaterial_le96824 material = self->def->material_a;
        fn_71001be020(object->sub, reinterpret_cast<const u64*>(&material.path));
    }
    {
        UnkMinimapObject_le96824* object = scenes.objects[2];
        UnkMinimapMaterial_le96824 material = self->def->material_a;
        fn_71001be020(object->sub, reinterpret_cast<const u64*>(&material.path));
    }
    {
        UnkMinimapObject_le96824* object = scenes.objects[1];
        UnkMinimapMaterial_le96824 material = self->def->material_b;
        fn_71001be020(object->sub, reinterpret_cast<const u64*>(&material.path));
    }
}

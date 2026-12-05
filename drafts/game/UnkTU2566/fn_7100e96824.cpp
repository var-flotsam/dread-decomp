// CTunableMinimapManager's unit (2566): adds or removes a key in the minimap's key list; when that changes
// whether the list is empty, saves or restores the minimap's view block and re-sets the map material on the
// three scene objects. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/tunable/CTunable.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkTU252.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

void fn_7100e96c60(void* self, const CStrId* id);

// The minimap's view settings.
struct UnkMinimapView_le96824 {
    u64 field_0x0;
    u32 field_0x8;
    u32 field_0xc;
    u64 field_0x10;
    u32 field_0x18;
    f32 field_0x1c;
    f32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    u8 field_0x34;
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

struct UnkMinimapSelf_le96824 {
    u8 pad_0x0[0x60];
    UnkMinimapDef_le96824* def;  // 0x60
    u8 pad_0x68[0x30];
    UnkMinimapView_le96824 view;        // 0x98
    UnkMinimapView_le96824 saved_view;  // 0xd0
    u8 pad_0x108[8];
    base::global::StringPoolEntry* field_0x110;
    u8 pad_0x118[0xd63e40 - 0x118];
    u8 keys[0x158];                     // 0xd63e40
    UnkMinimapObject_le96824* objects[3];  // 0xd63f98
    u8 pad_0xd63fb0[0xd64750 - 0xd63fb0];
    u32 field_0xd64750;
};

static inline void SetMaterial(UnkMinimapObject_le96824* object, const UnkMinimapMaterial_le96824& source) {
    UnkMinimapMaterial_le96824 material = source;
    fn_71001be020(object->sub, reinterpret_cast<const u64*>(&material.path));
}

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
    if (now) {
        self->saved_view = self->view;
        self->view.field_0xc = 0;
        self->view.field_0x10 = 0;
        self->view.field_0x20 = 1.0f;
        self->view.field_0x1c = fn_7100132fc0() / 1280.0f;
        self->view.field_0x24 = self->field_0xd64750;
    } else {
        if (self->field_0x110 != fn_7100de9bf8(g_unk_7101d47310)->data)
            fn_7100e96c60(self, fn_7100de9bf8(g_unk_7101d47310));
        self->view = self->saved_view;
    }
    SetMaterial(self->objects[0], self->def->material_a);
    SetMaterial(self->objects[2], self->def->material_a);
    SetMaterial(self->objects[1], self->def->material_b);
}

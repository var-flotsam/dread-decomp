// The map menu's unit (tools/tu_map.py unit 1689, hint GUI::CMapMenuController): returns the label kept for
// an id, or makes one (digital_big font, the marker kind's name and its gamma-corrected colour) and keeps it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkOneVector3.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/GUI/CLabel.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkMapMenuController.h"
#include "game/UnkTU1689.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "../../game_s7/UnkGuiS7.h"
#include "types.h"

using base::global::CStrId;
using base::global::StrIdBase;
using UnkGuiObj = UnkGuiDisplayObject;

struct UnkStruct_71011ebdb4;
struct UnkDisplayObject_l1d93e4;

// The marker kinds' names, one per kind.

struct UnkLabelMap_lb4190c;
void fn_7100b487e4(UnkLabelMap_lb4190c* self, u32 capacity);

// Labels by id: the labels and their ids side by side.
struct UnkLabelMap_lb4190c {
    UnkGuiDisplayObject** values;  // 0x0
    CStrId* keys;                  // 0x8
    u32 count;                     // 0x10
    u32 capacity;                  // 0x14
    u32 step;                      // 0x18

    UnkGuiDisplayObject** Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i) {
            if (keys[i].data == key.data)
                return &values[i];
        }
        return &values[count];
    }

    UnkGuiDisplayObject*& Add(const CStrId& key, UnkGuiDisplayObject* value) {
        if (count == capacity)
            fn_7100b487e4(this, step + count);
        new (&keys[count]) CStrId(key);
        values[count] = value;
        u32 n = ++count;
        UnkGuiDisplayObject** end = &values[n];
        return n ? end[-1] : values[0];
    }
};

struct UnkMapMenuController_lb4190c {
    u8 pad_0x0[0x398];
    UnkLabelMap_lb4190c labels;  // 0x398
};

struct UnkColor4_lb4190c {
    f32 r, g, b, a;
};

static inline const base::math::CVector3D* MarkerColors_lb4190c() {
    return reinterpret_cast<const base::math::CVector3D*>(&g_tunable_minimap_manager);
}

// The colour of a marker kind: one of nine kinds picks its entry of the table.
static inline const base::math::CVector3D* MarkerColor_lb4190c(const CStrId& kind) {
    const void* type = kind.data;
    if (type == g_unk_71727c7fe8.data)
        return &MarkerColors_lb4190c()[46];
    if (type == g_unk_71727c7ff0.data)
        return &MarkerColors_lb4190c()[47];
    if (type == g_unk_71727c7ff8.data)
        return &MarkerColors_lb4190c()[48];
    if (type == g_unk_71727c8000.data)
        return &MarkerColors_lb4190c()[49];
    if (type == g_unk_71727c8008.data)
        return &MarkerColors_lb4190c()[50];
    if (type == g_unk_71727c8010.data)
        return &MarkerColors_lb4190c()[51];
    if (type == g_unk_71727c8018.data)
        return &MarkerColors_lb4190c()[52];
    if (type == g_unk_71727c8020.data)
        return &MarkerColors_lb4190c()[53];
    return type == g_unk_71727c8028.data ? &MarkerColors_lb4190c()[54] : &g_vector3d_one;
}

// The name shown for a marker kind; an unknown kind shows itself.
static inline const StrIdBase& MarkerName_lb4190c(const CStrId& kind) {
    if (kind.data == g_unk_71727c7fe8.data)
        return g_unk_7172763cc8;
    if (kind.data == g_unk_71727c7ff0.data)
        return g_unk_7172763cd0;
    if (kind.data == g_unk_71727c7ff8.data)
        return g_unk_7172763cd8;
    if (kind.data == g_unk_71727c8000.data)
        return g_unk_7172763ce0;
    if (kind.data == g_unk_71727c8008.data)
        return g_unk_7172763ce8;
    if (kind.data == g_unk_71727c8010.data)
        return g_unk_7172763cf0;
    if (kind.data == g_unk_71727c8018.data)
        return g_unk_7172763cf8;
    if (kind.data == g_unk_71727c8020.data)
        return g_unk_7172763d00;
    if (kind.data == g_unk_71727c8028.data)
        return g_unk_7172763d08;
    if (kind.data == &g_string_pool->empty)
        return CStrId::Empty();
    return kind;
}

// Makes the label for an id and keeps it; returns its slot.
static inline UnkGuiDisplayObject*& Create_lb4190c(UnkMapMenuController_lb4190c* self, const CStrId* id,
                                                   const CStrId* kind) {
    const base::math::CVector3D* color = MarkerColor_lb4190c(*kind);
    f32 r = color->x;
    f32 g = color->y;
    f32 b = color->z;
    f32 gamma_r = powf(r, 1.0f / 2.2f);
    f32 gamma_g = powf(g, 1.0f / 2.2f);
    f32 gamma_b = powf(b, 1.0f / 2.2f);
    UnkColor4_lb4190c gamma = {gamma_r, gamma_g, gamma_b, 1.0f};

    UnkGuiRoot* root = g_unk_717271e8f8;
    auto* label = static_cast<UnkGuiDisplayObject*>(AllocateObject(0x340, 0xc));
    fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
    if (label) {
        label->vf_0x18();
        auto* v = reinterpret_cast<UnkTunableLabelView_b0266*>(label);
        v->name = *id;
        if (!v->field_0x187 &&
            (v->field_0x188 || v->field_0x184 ||
             (fn_71011cde14(label)->field_0x3c && (fn_71011ceac0(label) || fn_71011ceb34(label)))))
            fn_71011b5598(root, label);
    }
    fn_71011cde44(label, 2);
    {
        CStrId font("digital_big", true);
        CLabel_SetFont(static_cast<UnkGuiLabel*>(label), font);
    }
    const StrIdBase& name = MarkerName_lb4190c(*kind);
    ++name.data->reads;
    fn_71011ec424(label, name.data->string);
    unk_gui::fn_71011cfc24(reinterpret_cast<unk_gui::UnkGuiObj*>(label), reinterpret_cast<const unk_gui::UnkColor&>(gamma), 1);
    fn_71011cd5a0(label);
    fn_71011d93e4(reinterpret_cast<UnkDisplayObject_l1d93e4*>(self), reinterpret_cast<UnkDisplayObject_l1d93e4*>(label));
    return self->labels.Add(*id, label);
}

UnkGuiObj* fn_7100b4190c(UnkMapMenuController* self, const CStrId* key, CStrId name) {
    UnkMapMenuController_lb4190c* menu = reinterpret_cast<UnkMapMenuController_lb4190c*>(self);
    UnkGuiDisplayObject** found = menu->labels.Find(*key);
    if (found == &menu->labels.values[menu->labels.count])
        found = &Create_lb4190c(menu, key, &name);
    return *found;
}

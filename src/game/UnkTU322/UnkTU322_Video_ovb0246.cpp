// Unit 322 (no reliable name): a player's media object creation and the widget it adds for a video.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/global/CRntVector.h"
#include "game/UnkTU182.h"
#include "game/UnkTU223.h"
#include "game/UnkTU287.h"
#include "types.h"
#include "base/UnkPairArrays.h"
#include "base/UnkStrPair.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "engine/UnkGraphicsSystem.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU254.h"
#include "game/UnkTU322.h"
#include "game/UnkPathKey.h"

#include "game/UnkRef.h"

extern void* g_unk_7101a20470[];
extern void* g_unk_7101a20440[];

struct UnkMediaConstruct324;
void fn_710021e6e8(UnkMediaConstruct324* obj);
void fn_71002206fc(void* obj);
void fn_710021d394(char*, void*, u32);
void fn_710021ff8c(void* obj, void* pair);
s32 fn_710021ecb4(void* obj, const UnkPathKey& path, u32 a, bool b);

struct UnkCab8Obj_b0246 : UnkMediaObject {
    u8 pad_0x30[0xaa8];
    u64 field_0xad8;
    u8 field_0xae0[0x40];
};

struct UnkCab8Player_b0246 {
    u8 pad_0x0[0x18];
    base::global::CRntVector<UnkRef> list;  // 0x18
};

struct UnkCab8Pair_b0246 {
    UnkCab8Player_b0246* player;
    void (*callback)();
};

UnkRef fn_710021cab8(UnkPlayer* player, const UnkPathKey& path, u32 a, u32 b) {
    UnkCab8Player_b0246* self = reinterpret_cast<UnkCab8Player_b0246*>(player);
    void* mem = operator new(0xb20);
    __builtin_memset(mem, 0, 0xb20);
    fn_710021e6e8(static_cast<UnkMediaConstruct324*>(mem));
    *reinterpret_cast<void**>(mem) = &g_unk_7101a20470[2];
    UnkCab8Obj_b0246* obj = reinterpret_cast<UnkCab8Obj_b0246*>(mem);
    obj->field_0xad8 = 0;
    fn_71002206fc(obj->field_0xae0);
    *reinterpret_cast<void**>(mem) = &g_unk_7101a20440[2];
    {
        base::global::CRntVector<UnkRef>& list = self->list;
        UnkRef local;
        local.ptr = obj;
        obj->AddRef();
        u32 n = list.count;
        u32 cap = list.capacity;
        u32 new_cap = cap;
        if (cap <= n && list.step != 0)
            new_cap = list.GrownCapacity(n);
        if ((s32)n >= (s32)new_cap)
            for (;;) {
            }
        fn_710021d238(&list, new_cap);
        UnkRef* slot = &list.data[list.count];
        slot->ptr = nullptr;
        *slot = local;
        ++list.count;
    }
    UnkCab8Pair_b0246 pair = {self, reinterpret_cast<void (*)()>(&fn_710021d394)};
    fn_710021ff8c(obj, &pair);
    fn_710021ecb4(obj, path, a, b & 1);
    UnkRef result;
    UnkRef tmp;
    tmp.ptr = obj;
    result = tmp;
    tmp.ptr = nullptr;
    return result;
}

using base::global::CStrId;

struct UnkWidget;
struct UnkStruct_710020a5a0;
struct UnkMinimapVec3;
struct UnkBlendLayer_710019c284;

void* fn_71001d086c(UnkGraphicsSystem* self, const CStrId* key);
void fn_710021d58c(base::UnkPairArrays* self, u32 n);

struct UnkCd80Render_b0246 {
    u8 pad_0x0[0x78];
    u8* field_0x78;
    u8 pad_0x80[8];
    union {
        u32 field_0x88;
    };
};

struct UnkCd80Widget_b0246 {
    u8 pad_0x0[0x18];
    u8 field_0x18[0x160];
    UnkCd80Render_b0246* render;  // 0x178
};

struct UnkCd80Res_b0246 {
    u8 pad_0x0[0x20];
    CStrId name;  // 0x20
};

struct UnkCd80Ref_b0246 {
    UnkCd80Res_b0246* ptr;
};

struct UnkCd80Player_b0246 {
    u8 pad_0x0[0x40];
    base::UnkPairArrays widgets;  // 0x40
};

struct UnkCd80Zero_b0246 {
    u64 a;
    u32 b;

    UnkCd80Zero_b0246() : a(0), b(0) {}
};


static inline UnkCd80Widget_b0246* CreateWidget_b0246(UnkRenderManager* manager) {
    UnkWidget* created = nullptr;
    fn_710021d3d4(manager->field_0x218, nullptr, reinterpret_cast<UnkModelInstance**>(&created),
                  &base::global::CStrId::Empty());
    fn_7100219ae0(manager, reinterpret_cast<UnkSceneNode*>(created), 2);
    return reinterpret_cast<UnkCd80Widget_b0246*>(created);
}

static inline void SetScale_b0246(void* node, f32 y) {
    base::math::CVector2D scale;
    scale.x = 1.0f;
    scale.y = y;
    fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(node), &scale);
}

static inline void SetOrigin_b0246(void* node) {
    UnkCd80Zero_b0246 zero;
    fn_710020a4c4(node, *reinterpret_cast<const UnkMinimapVec3*>(&zero));
}

// A counted reference that is dropped by hand.
struct UnkMediaHandle_l21cc9c {
    UnkMediaObject* ptr;
};

struct UnkMedia324;

u32 fn_710021f2a8(UnkMediaObject* obj, const char* name);
void fn_710021cd80(UnkCd80Player_b0246* self, UnkCd80Ref_b0246* ref);
u32 fn_710021f858(UnkMedia324* self);

// Creates the media object for a path, tags it "int", adds the widget that shows it and returns the reference.
UnkRef fn_710021cc9c(UnkPlayer* self, const UnkStrPair_0x10* path, u32 a, bool b) {
    UnkRef result = fn_710021cab8(self, *reinterpret_cast<const UnkPathKey*>(path), a, b);
    UnkMediaObject* obj = result.ptr;
    fn_710021f2a8(obj, "int");
    // The widget call borrows a counted reference; it is dropped through obj once the call returns.
    UnkMediaHandle_l21cc9c widget_ref = {nullptr};
    if (obj) {
        obj->AddRef();
        if (widget_ref.ptr)
            widget_ref.ptr->Release();
        widget_ref.ptr = obj;
    }
    fn_710021cd80(reinterpret_cast<UnkCd80Player_b0246*>(self), reinterpret_cast<UnkCd80Ref_b0246*>(&widget_ref));
    if (obj)
        obj->Release();
    fn_710021f858(reinterpret_cast<UnkMedia324*>(result.ptr));
    return result;
}

void fn_710021cd80(UnkCd80Player_b0246* self, UnkCd80Ref_b0246* ref) {
    UnkCd80Widget_b0246* widget = CreateWidget_b0246(g_unk_7101d47300);
    void* node = widget->field_0x18;
    fn_710020ac34(reinterpret_cast<UnkToggle*>(node), true);
    fn_71001c3504(reinterpret_cast<UnkObject_71001c3504*>(widget->render),
                  reinterpret_cast<const base::UnkStrIdMember*>(&ref->ptr->name));
    void* entry = fn_71001d086c(reinterpret_cast<UnkGraphicsSystem*>(g_unk_710b372a98), &ref->ptr->name);
    u32 height, width;
    fn_71001606c0(entry, &height, &width);
    SetScale_b0246(node, (f32)width / (f32)height);
    SetOrigin_b0246(node);
    u8* layer = widget->render->field_0x78;
    layer[0x181] = 0;
    fn_710019c284(reinterpret_cast<UnkBlendLayer_710019c284*>(layer));
    widget->render->field_0x88 = 0;
    fn_710019c564(widget->render->field_0x78, 1.0f, 1.0f, 1.0f, 1.0f);
    fn_710020ad90(node, -30000);
    UnkCd80Res_b0246* res = ref->ptr;
    if (self->widgets.count == self->widgets.capacity)
        fn_710021d58c(&self->widgets, self->widgets.step + self->widgets.count);
    u64* values = self->widgets.values;
    base::global::StringPoolEntry* name = res->name.data;
    __builtin_memcpy(&values[self->widgets.count], &name, 8);
    if (&g_string_pool->empty != name)
        ++name->ref_count;
    u64* keys = self->widgets.keys;
    __builtin_memcpy(&keys[self->widgets.count], &widget, 8);
    self->widgets.count++;
}

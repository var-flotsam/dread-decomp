// UnkTU2566 (the minimap's unit): takes the map down when its scenario ends: the owner's callbacks and the two
// global ones leave their sets, its objects leave the render manager, a zoomed view gets its saved settings
// back, and the references, ids and records it holds are dropped.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/core/CAsset.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/ChainedHashSet.h"
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityLayout.h"
#include "game/CBreakableHintComponent.h"
#include "game/CGunComponent.h"
#include "game/CInputComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkItemBase_71011a91c4.h"
#include "game/UnkMinimapCallback.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU372.h"
#include "game/UnkTU39.h"
#include "game/UnkTU883.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

extern "C" void* memset(void*, int, unsigned long);

struct UnkHintRef_ovb0093;
void fn_7100eb437c(base::DeferredSet<void>* set, void* item);
void fn_7100eb3d9c(char* value);  // a record's destructor

static inline void LeaveHintSet(UnkMinimapCallback& callback) {
    callback.Leave([](UnkMinimapCallback* cb) {
        fn_7100752ba8(static_cast<base::DeferredSet<UnkHintRef_ovb0093>*>(cb->set),
                      reinterpret_cast<UnkHintRef_ovb0093*>(cb));
    });
}
static inline void LeaveAreaSet(UnkMinimapCallback& callback) {
    callback.Leave([](UnkMinimapCallback* cb) { fn_71005c4828(cb->set, &cb->set); });
}

// An object drawn by the minimap's pass; the render manager knows it by its second base.
struct UnkPassObjectBase_le8efac {
    void* vtable;
};
struct UnkPassObject_le8efac : UnkPassObjectBase_le8efac, UnkItemBase_71011a91c4 {};

// A rectangle, copied side by side.
struct UnkRect_le8efac {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    UnkRect_le8efac& operator=(const UnkRect_le8efac& other) {
        x = other.x;
        y = other.y;
        width = other.width;
        height = other.height;
        return *this;
    }
};

// The minimap's view settings.
struct UnkMinimapView_le8efac {
    CVector3D position;
    UnkRect_le8efac rect;  // 0xc
    f32 field_0x1c;
    f32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    bool field_0x34;
};
static_assert(sizeof(UnkMinimapView_le8efac) == 0x38, "layout");

// The map menu's entry: a counted object with the GUI object it shows.
struct UnkMinimapEntry_le8efac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void Release();  // 0x10
    u32 ref_count;           // 0x8
    void* object;            // 0x10
};

// A record of the pooled set: its value, then the next record of its bucket.
struct UnkMinimapRecord_le8efac {
    char value[0x15f8];
    UnkMinimapRecord_le8efac* next;
};

struct UnkMinimapRecordSet_le8efac : base::global::PooledChainedHashSet<UnkMinimapRecord_le8efac> {
    void Clear() {
        if (node_count) {
            const u32 n = buckets.count;
            for (u32 i = 0; i < n; ++i) {
                UnkMinimapRecord_le8efac* record = *reinterpret_cast<UnkMinimapRecord_le8efac**>(
                    fn_7100eb3814(reinterpret_cast<UnkRecordBuckets*>(this), i));
                while (record) {
                    UnkMinimapRecord_le8efac* next = record->next;
                    fn_7100eb3d9c(record->value);
                    node_allocator->Free(record);
                    ++version;
                    record = next;
                }
            }
            memset(buckets.data, 0, (u64)buckets.capacity * sizeof(void*));
            node_count = 0;
            first_node = nullptr;
            first_bucket = -1;
        }
    }
};

struct UnkMinimapInputOwner_le8efac {
    u8 pad_0x0[0x1d8];
    void* input;  // 0x1d8
};

// This function's own view of the owner.
struct UnkMinimapOwner_le8efac {
    u8 pad_0x0[0x68];
    base::core::CAsset* field_0x68;
    u8 pad_0x70[0x98 - 0x70];
    UnkMinimapView_le8efac view;        // 0x98
    UnkMinimapView_le8efac saved_view;  // 0xd0
    u8 pad_0x108[8];
    CStrId area;  // 0x110
    u8 pad_0x118[0xd63d68 - 0x118];
    bool field_0xd63d68;
    bool field_0xd63d69;
    u8 pad_0xd63d6a[0xd63d90 - 0xd63d6a];
    u8 timer_0xd63d90[0xb0];
    u8 timer[0xb0];                 // 0xd63e40
    UnkAbilityInputListener input;  // 0xd63ef0
    UnkBaseComponent* input_target;
    UnkMinimapEntry_le8efac* entry;  // 0xd63f40
    void* camera;
    void* viewport;
    CRntVector<UnkPassObject_le8efac*> objects;  // 0xd63f58
    UnkPassObject_le8efac* pass_objects[6];      // 0xd63f80
    u8 pad_0xd63fb0[0xd63fd8 - 0xd63fb0];
    UnkMinimapCallback callbacks[20];  // 0xd63fd8
    u8 pad_0xd641b8[0xe];
    bool limit;  // 0xd641c6
    u8 pad_0xd641c7;
    CVector2D saved_size;  // 0xd641c8
    u8 pad_0xd641d0[0x40];
    UnkMinimapRecordSet_le8efac records;  // 0xd64210
    u8 pad_0xd642a0[0x50];
    CRntVector<CStrId> field_0xd642f0;
    u8 pad_0xd64318[0x78];
    CRntVector<CStrId> field_0xd64390;
};
static_assert(__builtin_offsetof(UnkMinimapOwner_le8efac, input) == 0xd63ef0, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le8efac, pass_objects) == 0xd63f80, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le8efac, callbacks) == 0xd63fd8, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le8efac, saved_size) == 0xd641c8, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le8efac, records) == 0xd64210, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le8efac, field_0xd642f0) == 0xd642f0, "layout");
static_assert(__builtin_offsetof(UnkMinimapOwner_le8efac, field_0xd64390) == 0xd64390, "layout");

// The input component of the component's actor.
inline void* InputOf_le8efac(UnkBaseComponent* component) {
    return static_cast<UnkMinimapInputOwner_le8efac*>(component->field_0x30)->input;
}

// Takes the slot's object off the render manager's layer and forgets it.
static inline void RemoveObject(UnkPassObject_le8efac*& slot) {
    if (slot) {
        fn_71002199d8(g_unk_7101d47300, slot, 6);
        slot = nullptr;
    }
}

// Whether `a` and `b` differ by more than the tolerance.
inline bool Differs_le8efac(const f32& a, const f32& b) {
    return a - g_unk_7101647774 > b || a + g_unk_7101647774 < b;
}

void fn_7100e8efac(UnkMinimapOwner_le8efac* self) {
    if (self->input_target && self->input_target->field_0x30 && InputOf_le8efac(self->input_target))
        fn_7100872908(InputOf_le8efac(self->input_target), &self->input);
    self->input_target = nullptr;

    UnkMinimapCallback* callbacks = self->callbacks;
    callbacks[15].Leave([](UnkMinimapCallback* cb) {
        fn_71004f3ea4(static_cast<base::DeferredSet<void>*>(cb->set), cb);
    });
    callbacks[16].Leave([](UnkMinimapCallback* cb) {
        fn_7100eb437c(static_cast<base::DeferredSet<void>*>(cb->set), cb);
    });
    LeaveAreaSet(g_unk_71727cbd60);
    LeaveAreaSet(g_unk_71727cbd78);
    LeaveHintSet(callbacks[4]);
    LeaveHintSet(callbacks[5]);
    LeaveHintSet(callbacks[7]);
    LeaveHintSet(callbacks[6]);
    LeaveHintSet(callbacks[9]);
    LeaveHintSet(callbacks[8]);
    LeaveHintSet(callbacks[10]);
    LeaveHintSet(callbacks[11]);
    LeaveHintSet(callbacks[12]);
    LeaveHintSet(callbacks[13]);
    LeaveHintSet(callbacks[14]);
    callbacks[19].Leave([](UnkMinimapCallback* cb) {
        fn_71002b46ec(static_cast<UnkLinkList*>(cb->set), reinterpret_cast<UnkLinkList**>(&cb->set));
    });
    callbacks[18].Leave([](UnkMinimapCallback* cb) { fn_7100840f50(cb->set, &cb->set); });

    for (UnkPassObject_le8efac* object : self->objects)
        fn_71002199d8(g_unk_7101d47300, object, 6);
    self->objects.Clear();
    RemoveObject(self->pass_objects[0]);
    RemoveObject(self->pass_objects[2]);
    RemoveObject(self->pass_objects[1]);
    RemoveObject(self->pass_objects[3]);
    RemoveObject(self->pass_objects[4]);
    RemoveObject(self->pass_objects[5]);

    fn_710002fa90(self->timer_0xd63d90);
    if (fn_710002fb70(self->timer))
        self->view = self->saved_view;
    fn_710002fa90(self->timer);

    if (self->entry && self->entry->object) {
        fn_71011b57c4(g_unk_717271e8f8, self->entry->object);
        if (UnkMinimapEntry_le8efac* entry = self->entry) {
            if (--entry->ref_count == 0)
                entry->Release();
            self->entry = nullptr;
        }
    }
    if (base::core::CAsset* asset = self->field_0x68) {
        if (--asset->ref_count == 0)
            fn_710001737c(asset);
        self->field_0x68 = nullptr;
    }
    self->area = CStrId::Empty();
    self->field_0xd63d68 = false;
    self->field_0xd63d69 = false;

    if (Differs_le8efac(self->saved_size.x, g_unk_7101647780.x) ||
        Differs_le8efac(self->saved_size.y, g_unk_7101647780.y)) {
        self->view.rect.width = self->saved_size.x;
        self->view.rect.height = self->saved_size.y;
        self->saved_size.x = g_unk_7101647780.x;
        self->saved_size.y = g_unk_7101647780.y;
    }
    self->limit = false;
    self->records.Clear();
    self->field_0xd64390.Clear();
    self->field_0xd642f0.Clear();
}

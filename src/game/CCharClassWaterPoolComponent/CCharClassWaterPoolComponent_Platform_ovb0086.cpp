// CCharClassWaterPoolComponent's unit (tools/tu_map.py): the copy assignment of the callback-set array
// iterator's cached value (fn_710090c404), the start that links the pool's platform through its weak
// handle (fn_7100909368) and the component's destructor (fn_7100908424).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/ErasedValueVector.h"
#include "base/CountedRef.h"
#include "base/UnkStrIdTable.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCharClassLavaPoolComponent.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassWaterPoolComponent.h"
#include "game/CLiquidSimulationComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkTU2506.h"
#include "game/UnkTU365.h"
#include "game/UnkWaterPoolPlatform_b0086.h"
#include "game/UnkXformNode.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A callback set element as the iterator's cached value holds it (the UnkCallbackSetElem of
// fn_710090dbb4.cpp): a vtable, the callbacks, a word, the owner handle and the element's own word.
struct UnkWaterPoolElem_b0086 {
    void* vtable;
    ErasedValueVector callbacks;  // 0x8
    u32 field_0x30;
    base::CountedRef owner;  // 0x38
    u32 field_0x40;
};
static_assert(__builtin_offsetof(UnkWaterPoolElem_b0086, field_0x40) == 0x40, "UnkWaterPoolElem_b0086 layout");

// The cached (index, element) value: empty (0), owned (1) or referring to an iterator's (2).
struct UnkWaterPoolIterValue_b0086 {
    union {
        struct {
            u32 index;
            UnkWaterPoolElem_b0086 element;
        } value;
        struct {
            u32* index;
            UnkWaterPoolElem_b0086* element;
        } ref;
    };
    u32 state;  // 0x50

    u32& Index() { return state == 2 ? *ref.index : value.index; }
    UnkWaterPoolElem_b0086& Element() { return state == 2 ? *ref.element : value.element; }
};

UnkWaterPoolIterValue_b0086* fn_710090c404(UnkWaterPoolIterValue_b0086* self, UnkWaterPoolIterValue_b0086* other) {
    if (self == other)
        return self;
    self->Index() = other->Index();
    UnkWaterPoolElem_b0086& src = other->Element();
    UnkWaterPoolElem_b0086& dst = self->Element();
    const base::CountedRef* src_owner = &src.owner;
    fn_710031d208(&dst.owner, src_owner);
    dst.field_0x30 = src.field_0x30;
    fn_710023b29c(&dst.callbacks, &src.callbacks);
    dst.field_0x40 = src.field_0x40;
    return self;
}

struct UnkWaterPoolComponent_b0086 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168();
    virtual void vf_0x170();
    virtual base::math::Vector3 vf_0x178();
    u8 pad_0x8[0x28];
    void* field_0x30;
    u8 pad_0x38[0xc88 - 0x38];
    WeakHandle* platform;  // 0xc88
};

void fn_7100909368(UnkWaterPoolComponent_b0086* self) {
    CCharClassLiquidPoolComponent_ResetLevelAndSurfaceBox(self);
    UnkWaterPoolPlatform_b0086* platform = fn_71008fbfc0(self->field_0x30);
    if (!platform)
        return;
    fn_7100905bdc(platform, self->vf_0x178().x, false);
    AssignRef(&self->platform, GetWeakHandle(platform));
}

using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkCallbackSetVector_7101a33fa0;

// The collision manager, created on first use (as src/game/CSubAreaManager.cpp declares it).
struct UnkManager_7100863a8c;
struct UnkCollisionObject;

static inline UnkManager_7100863a8c* CollisionManager() {
    if (!g_unk_71726a4788) {
        UnkManager_7100863a8c* m = static_cast<UnkManager_7100863a8c*>(AllocateObject(0x6b0, 0x3f));
        fn_7100d46804(m);
        g_unk_71726a4788 = m;
    }
    return g_unk_71726a4788;
}

// An engine array (base::global::CRntVector's layout) whose elements need no destructor here.
struct UnkWaterPoolArray_b0086 {
    void* data;
    u32 count;
    u32 capacity;
    u8 pad_0x10[0x10];
    base::IAllocator* allocator;  // +0x20
};

// Releases a string id in two steps (the id and its count reloaded after the decrement).
static inline void ReleaseId(StringPoolEntry** id) {
    if (StringPool* pool = g_string_pool) {
        if (*id && *id != &pool->empty) {
            --(*id)->ref_count;
            if ((*id)->ref_count == 0) {
                StringPool_Release(pool, *id);
                pool = g_string_pool;
            }
        }
        *id = &pool->empty;
    }
}

struct UnkWaterPoolComponent2_b0086 : UnkBaseComponent {
    u8 pad_0x40[0xc90 - 0x40];
    UnkWaterPoolArray_b0086 callbacks;  // 0xc90, the callback sets (fn_710090dbb4.cpp)
    u8 pad_0xcb8[0x10];
    StringPoolEntry* field_0xcc8;  // CStrId
    UnkOwnedStrIdTable field_0xcd0;
    u8 pad_0xcf8[8];
    UnkWaterPoolArray_b0086 field_0xd00;
    StringPoolEntry* field_0xd28;  // CStrId
    u8 pad_0xd30[8];
    UnkCollisionObject* collision;  // 0xd38
};
static_assert(__builtin_offsetof(UnkWaterPoolComponent2_b0086, collision) == 0xd38, "layout");

// The destructor: the collision object is handed back to the collision manager, the members are
// released in reverse order, then the base destructor runs.
void fn_7100908424(UnkWaterPoolComponent2_b0086* self) {
    self->vtable = g_unk_7101a80ed8 + 2;
    if (self->collision) {
        fn_7100d46c60(CollisionManager(), self->collision);
        self->collision = nullptr;
    }
    ReleaseId(&self->field_0xd28);
    if (self->field_0xd00.data) {
        self->field_0xd00.count = 0;
        self->field_0xd00.allocator->Free(self->field_0xd00.data);
        self->field_0xd00.capacity = 0;
    }
    self->field_0xcd0.~UnkOwnedStrIdTable();
    ReleaseId(&self->field_0xcc8);
    if (self->callbacks.data) {
        fn_710090d2f4(reinterpret_cast<UnkCallbackSetVector_7101a33fa0*>(&self->callbacks), 0);
        self->callbacks.allocator->Free(self->callbacks.data);
        self->callbacks.capacity = 0;
    }
    CCharClassLiquidPoolComponent_Destroy(self);
}

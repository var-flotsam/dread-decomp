// CCharClassFrozenAsPlatformComponent's unit (tools/tu_map.py unit 1261): fn_71007fc9d4, after the
// base step (fn_71011ace94), appends the id table's string id at +0xec8 (the table fn_7100031894
// builds) to the string-id list at +0xd8, and returns the base step's result.
// Inferred names, layouts and comments are unchecked unless marked.
#include <new>

#include "base/UnkCloneRecords.h"
#include "base/UnkDestructors.h"
#include "base/UnkPooledStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CCharClassComponent.h"
#include "game/CCharClassFrozenComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkStrIdSplit.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;
using base::global::StringPool;

struct UnkModelEntity;

struct UnkFrozenAsPlatform_b0119 {
    u8 pad_0x0[0xd8];
    base::UnkStrIdVec ids;  // 0xd8
};

// `arg` (x1) reaches the base step untouched.
bool fn_71007fc9d4(UnkFrozenAsPlatform_b0119* self, void* arg) {
    bool r = fn_71011ace94(reinterpret_cast<UnkModelEntity*>(self), arg);
    self->ids.PushBack(GameManagerIdTable().field_0xec8);
    return r;
}

// CCharClassFrozenAsPlatformComponent's unit (tools/tu_map.py unit 1261): fn_71007fd04c resizes a
// string-id vector (base::UnkStrIdVec) to `count` ids: growing reserves (fn_710000542c) and
// constructs empty ids in place; shrinking releases the ids past the new end.
// Inferred names, layouts and comments are unchecked unless marked.
void fn_71007fd04c(base::UnkStrIdVec* self, u32 count) {
    if (self->count < count) {
        self->Reserve(count);
        for (u32 i = self->count; i < count; ++i) {
            // An empty id, constructed in place.
            CStrId& id = self->data[i];
            id.data = nullptr;
            if (!g_string_pool)
                base::global::EnsureStringPool();
            id.data = &g_string_pool->empty;
        }
    } else if (self->count > count) {
        for (u64 i = count; i < self->count; ++i)
            self->data[i].Reset();
    } else {
        return;
    }
    self->count = count;
}

// CCharClassFrozenAsPlatformComponent's unit (tools/tu_map.py unit 1261): its destructor
// (fn_71007fc850): the string id at +0x108, the string-id vector at +0xd8 (freed through its
// allocator), the string id at +0xd0 and the string at +0xa0 are released, then the base's
// destructor runs (fn_71007ee5bc). Inferred names, layouts and comments are unchecked unless marked.
extern char g_unk_7101a74408[];  // the class's vtable (reached through the GOT)

struct UnkFrozenAsPlatformComponent_b0119 {
    char* vtable;
    u8 pad_0x8[0x98];
    u8 sCollisionMaskToFreeze[0x30];  // a base::global::CRntString with its storage
    base::UnkStrIdMember field_0xd0;
    base::global::CRntVector<base::UnkStrIdMember> field_0xd8;
    u8 pad_0x100[0x8];
    base::UnkStrIdMember field_0x108;
};
static_assert(__builtin_offsetof(UnkFrozenAsPlatformComponent_b0119, field_0x108) == 0x108,
              "UnkFrozenAsPlatformComponent_b0119 layout");

void fn_71007fc850(UnkFrozenAsPlatformComponent_b0119* self) {
    self->vtable = g_unk_7101a74408 + 0x10;
    self->field_0x108.~UnkStrIdMemberOf();
    self->field_0xd8.Free();
    self->field_0xd0.~UnkStrIdMemberOf();
    CRntString_Destroy(reinterpret_cast<base::global::CRntString*>(self->sCollisionMaskToFreeze));
    fn_71007ee5bc(reinterpret_cast<char*>(self));
}

// CCharClassFrozenAsPlatformComponent's unit (tools/tu_map.py unit 1261): its constructor
// (fn_71007fc694): the base's (fn_71007ee4c8), then the string "DAMAGE" at +0xa0, the empty id at
// +0xd0, a string-id vector at +0xd8 (flags 0xf) reserved for 4, 100.0 at +0x100, the empty id at
// +0x108 and (100, 100) at +0x110 (the class as the constructor sees it).
// Inferred names, layouts and comments are unchecked unless marked.
struct UnkFrozenIceBase_b44a2;

struct UnkFrozenAsPlatformInit_b0119 {
    char* vtable;
    u8 pad_0x8[0x98];
    u8 sCollisionMaskToFreeze[0x30];  // a base::global::CRntString with its storage
    CStrId field_0xd0;
    base::global::CRntVector<base::UnkPooledString> field_0xd8;
    f32 fPlatformDepth;
    u8 pad_0x104[0x4];
    CStrId sIceCubeCharClass;
    u64 field_0x110;  // two floats

    // Grows the vector at +0xd8: the ids are moved bitwise and the old ones released.
    inline void ReserveIds(u32 capacity) {
        base::global::CRntVector<base::UnkPooledString>* v = &field_0xd8;
        if (v->capacity >= capacity)
            return;
        auto* ids = static_cast<base::UnkPooledString*>(v->allocator->Allocate((u64)capacity * sizeof(base::UnkPooledString), 8, v->flags));
        if (base::UnkPooledString* old = v->data) {
            u64 j = 0;
            for (u32 i = 0; i < v->count; ++i, ++j, ++old) {
                __builtin_memcpy(&ids[j], old, sizeof(base::UnkPooledString));
                StringPool* pool = g_string_pool;
                old->data = &pool->empty;
                if ((pool = g_string_pool)) {
                    if (old->data != &pool->empty) {
                        --old->data->ref_count;
                        if (old->data->ref_count == 0) {
                            StringPool_Release(pool, old->data);
                            pool = g_string_pool;
                        }
                    }
                    old->data = &pool->empty;
                }
            }
            v->allocator->Free(v->data);
        }
        v->data = ids;
        v->capacity = capacity;
    }
};

void fn_71007fc694(UnkFrozenAsPlatformInit_b0119* self) {
    CCharClassFrozenComponent_ConstructBase(reinterpret_cast<UnkFrozenIceBase_b44a2*>(self));
    self->vtable = g_unk_7101a74408 + 0x10;
    new (self->sCollisionMaskToFreeze) base::global::CRntString("DAMAGE");
    new (&self->field_0xd0) CStrId(base::global::CStrId::Empty());
    new (&self->field_0xd8) base::global::CRntVector<base::UnkPooledString>(0xf);
    self->ReserveIds(4);
    self->fPlatformDepth = 100.0f;
    new (&self->sIceCubeCharClass) CStrId(base::global::CStrId::Empty());
    self->field_0x110 = 0x42c8000042c80000;
}

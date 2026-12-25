// CActorComponent's unit: looks up a reflected type by the id of the owner's name, and when it is
// a class derived from CActorComponent with an in-place constructor, creates one (allocation flags 5),
// constructs it and registers it with the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/animation/CBlendSpaceResource.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU83.h"
#include "types.h"

using base::global::StringPoolEntry;
using base::global::StringPool;

extern char g_unk_717269fef8[] __attribute__((visibility("hidden")));

struct UnkNameData {
    u8 pad_0x0[0x30];
    u64 hash;
};

struct UnkNamed_l24f71c {
    u8 pad_0x0[0x10];
    UnkNameData* name;
};

struct UnkNamedOwner {
    UnkNamed_l24f71c* named;
};

struct UnkCompTypeView {
    u8 pad_0x0[0x18];
    u64 size;
    u8 pad_0x20[0x8];
    void (*construct)(void* object);
};

struct UnkNewComponent {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38(UnkNamedOwner* owner);
};

// As its caller (src/game/UnkTU341/UnkTU341_Actor_ovb0226.cpp) declares it; its views are cast to this file's.
struct UnkEntry_7100232160;
struct UnkEntryComponent_7100232160;

// NON_MATCHING(functional): Control flow differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
UnkEntryComponent_7100232160* fn_710024f71c(UnkEntry_7100232160** entry_owner) {
    UnkNamedOwner* self = reinterpret_cast<UnkNamedOwner*>(entry_owner);
    StringPoolEntry* name = reinterpret_cast<StringPoolEntry*>(self->named->name);
    if (name != &g_string_pool->empty)
        ++name->ref_count;
    UnkNewComponent* result = nullptr;
    UnkVersionRegistry* registry = g_unk_7101d4c8d0;
    u64 id = reinterpret_cast<UnkNameData*>(name)->hash;
    auto* entry = reinterpret_cast<base::reflection::ReflectedObject*>(fn_71000a5118(registry, &id));
    if (entry && fn_710009d50c(entry->refl_GetDynamicClass(), fn_7100096100())) {
        auto* type = reinterpret_cast<const base::reflection::CType*>(entry);
        fn_710024e3c8();
        auto* view = reinterpret_cast<const UnkCompTypeView*>(entry);
        if (fn_710009d50c(type, reinterpret_cast<const base::reflection::CType*>(g_unk_717269fef8)) &&
            view->construct) {
            void* p = GetDefaultAllocator()->Allocate(view->size, 8, 5);
            if (p) {
                view->construct(p);
                result = static_cast<UnkNewComponent*>(p);
                result->vf_0x38(self);
            }
        }
    }
    StringPool* pool = g_string_pool;
    if (pool) {
        if (name != &pool->empty) {
            if (--name->ref_count == 0)
                StringPool_Release(pool, name);
        }
    }
    return reinterpret_cast<UnkEntryComponent_7100232160*>(result);
}

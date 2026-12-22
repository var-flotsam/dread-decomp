// CGameManager::CTunableGameManager's unit (tools/tu_map.py unit 2553): adds an entity to the manager,
// dropping it from the list of taken objects and filing it by id in one of two maps.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2730.h"
#include "types.h"

// Signature as src/game/CActorDef/CActorDef_ModeFlag.cpp defines it.
struct UnkActorDefFlags345;
bool fn_7100255268(const UnkActorDefFlags345* self);
// Signature as src/lifted/lifted_0d8.cpp defines it.
void fn_7100d8b984(char* p0, char* p1);

using base::reflection::ReflectedObject;

// The class test: the object's class first, then the descriptor.
template <const base::reflection::CClass* (*GetClass)()>
static inline bool IsKindOf_de9f78(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), GetClass());
}

struct UnkEntity_de9f78 : ReflectedObject {
    u8 pad_0x8[0x20];
    ReflectedObject* field_0x28;  // its definition (a CActorDef, or a CCharClass)
    base::global::CStrId field_0x30;  // its id
};

struct UnkCharClass_de9f78 : ReflectedObject {
    u8 pad_0x8[0x128];
    u32 field_0x130;  // a kind (1 is none)
    u8 pad_0x134[0x4];
    bool field_0x138;
};

// The list of taken objects.
struct UnkTakenNode_de9f78 {
    UnkEntity_de9f78* object;
    UnkTakenNode_de9f78* next;
};

struct UnkTakenList_de9f78 {
    u32 count;
    u8 pad_0x4[0x4];
    UnkTakenNode_de9f78* head;
    UnkTakenNode_de9f78* tail;
    base::IAllocator* allocator;

    UnkTakenNode_de9f78* Find(const UnkEntity_de9f78* object) {
        for (UnkTakenNode_de9f78* node = head; node; node = node->next)
            if (node->object == object)
                return node;
        return nullptr;
    }

    void Erase(UnkTakenNode_de9f78* node) {
        UnkTakenNode_de9f78* prev = nullptr;
        for (UnkTakenNode_de9f78* next = head; next;) {
            UnkTakenNode_de9f78* cur = next;
            next = cur->next;
            if (cur != node) {
                prev = cur;
                continue;
            }
            if (prev) {
                prev->next = next;
                if (tail == node)
                    tail = prev;
            } else {
                head = next;
            }
            if (--count == 0) {
                head = nullptr;
                tail = nullptr;
            }
            allocator->Free(node);
            return;
        }
    }
};

// The maps of entities by id: buckets chained through `bucket_next`, all nodes in one list.
struct UnkEntityNode_de9f78 {
    base::global::CStrId key;
    UnkEntity_de9f78* value;
    UnkEntityNode_de9f78* next;
    UnkEntityNode_de9f78* prev;
    UnkEntityNode_de9f78* bucket_next;

    UnkEntityNode_de9f78(const base::global::CStrId& id, UnkEntity_de9f78* entity)
        : key(id), value(entity), next(nullptr), prev(nullptr), bucket_next(nullptr) {}
};

struct UnkEntityMap_de9f78 {
    base::IAllocator* allocator;
    u32 alloc_flags;
    u32 count;
    UnkEntityNode_de9f78** buckets;
    u32 bucket_count;
    u32 divisor;  // a key's bucket is its hash modulo this
    u8 pad_0x20[0x18];
    UnkEntityNode_de9f78* tail;
    UnkEntityNode_de9f78* head;

    void Insert(UnkEntity_de9f78* entity) {
        UnkEntityNode_de9f78** bucket = nullptr;
        if (bucket_count) {
            u32 index = entity->field_0x30.Hash() % divisor;
            bucket = buckets + index;
        }
        UnkEntityNode_de9f78* chain = *bucket;
        UnkEntityNode_de9f78* node =
            static_cast<UnkEntityNode_de9f78*>(allocator->Allocate(sizeof(UnkEntityNode_de9f78), 8, alloc_flags));
        if (node)
            new (node) UnkEntityNode_de9f78(entity->field_0x30, entity);
        node->bucket_next = chain;
        *bucket = node;
        if (head) {
            if (tail) {
                node->prev = tail;
                tail->next = node;
            }
        } else {
            head = node;
        }
        tail = node;
        ++count;
    }
};
static_assert(sizeof(UnkEntityMap_de9f78) == 0x48, "UnkEntityMap_de9f78 placeholder layout");

// What the manager keeps for one kind of character class.
struct UnkKindEntry_de9f78 {
    u8 pad_0x0[0x100];
};

struct UnkGameManager_de9f78 {
    u8 pad_0x0[0x25f8];
    UnkEntityMap_de9f78 field_0x25f8;
    UnkEntityMap_de9f78 field_0x2640;
    u8 pad_0x2688[0xe8];
    UnkTakenList_de9f78 field_0x2770;
    u8 pad_0x2790[0xb8];
    UnkKindEntry_de9f78 field_0x2848[1];  // by character class kind; the count is not known
};
static_assert(__builtin_offsetof(UnkGameManager_de9f78, field_0x2770) == 0x2770, "placeholder layout");
static_assert(__builtin_offsetof(UnkGameManager_de9f78, field_0x2848) == 0x2848, "placeholder layout");

// The parameter types are the ones UnkTU2553_Refresh_ldec088.cpp calls it with.
struct UnkGameManager;
struct UnkEntity_ldec088;

void fn_7100de9f78(UnkGameManager* self, UnkEntity_ldec088* object_to_add) {
    auto* manager = reinterpret_cast<UnkGameManager_de9f78*>(self);
    auto* entity = reinterpret_cast<UnkEntity_de9f78*>(object_to_add);
    if (UnkTakenNode_de9f78* taken = manager->field_0x2770.Find(entity))
        manager->field_0x2770.Erase(taken);

    ReflectedObject* def = entity->field_0x28;
    const ReflectedObject* actor_def = def && IsKindOf_de9f78<fn_7100254b14>(def) ? def : nullptr;
    if (fn_7100255268(reinterpret_cast<const UnkActorDefFlags345*>(actor_def)))
        manager->field_0x2640.Insert(entity);
    else
        manager->field_0x25f8.Insert(entity);

    if (IsKindOf_de9f78<fn_7100d70c20>(entity)) {
        ReflectedObject* object = entity->field_0x28;
        UnkCharClass_de9f78* char_class =
            IsKindOf_de9f78<fn_71011abbd4>(object) ? static_cast<UnkCharClass_de9f78*>(object) : nullptr;
        if (char_class->field_0x138)
            fn_71011991c4(g_unk_7101d47330, entity);
        object = entity->field_0x28;
        if (object && IsKindOf_de9f78<fn_71011abbd4>(object)) {
            u32 kind = static_cast<UnkCharClass_de9f78*>(object)->field_0x130;
            if (kind != 1)
                fn_7100d8b984(reinterpret_cast<char*>(&manager->field_0x2848[kind]), reinterpret_cast<char*>(entity));
        }
    }

    if (UnkWeakTarget* target = fn_71007e4924(entity))
        fn_7101176a88(reinterpret_cast<UnkActorTarget*>(target), true);
}

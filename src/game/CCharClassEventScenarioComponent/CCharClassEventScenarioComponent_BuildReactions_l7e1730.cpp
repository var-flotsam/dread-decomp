// CCharClassEventScenarioComponent unit (tools/tu_map.py unit 1251): rebuilds the lists of actions the scenario
// plays. For each linked actor the class's actions are sorted by their prefix (relax, relax2react, react,
// react2relax) and those with the same ending are grouped. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/ErasedValueVector.h"
#include "base/UnkDestructors.h"
#include "base/core/CAsset.h"
#include "base/global/CRntString.h"
#include "base/global/CRntStringAssign.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkScenarioIdList_ovb0097.h"
#include "game/UnkTU341.h"
#include "game/UnkTU57.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::global::StrIdBase;
using base::global::StringPool;

// A string with 0x80 bytes of inline storage (0xc8 bytes): its allocator object follows it.
struct UnkText_l7e1730 {
    alignas(CRntString) u8 text[sizeof(CRntString)];
    void** storage_vtable;  // 0x30
    u8 storage[0x80];       // 0x38
    u64 field_0xb8;
    u32 field_0xc0;

    CRntString* Str() { return reinterpret_cast<CRntString*>(text); }
    const CRntString* Str() const { return reinterpret_cast<const CRntString*>(text); }
    bool IsEmpty() const { return !Str()->data || !*Str()->data; }

    UnkText_l7e1730() {
        CRntString_InitWithAllocator(Str(), reinterpret_cast<base::IAllocator*>(&storage_vtable));
        storage_vtable = g_unk_7101a1b750 + 2;
        field_0xb8 = 0;
        field_0xc0 = 0;
    }
    explicit UnkText_l7e1730(const CRntString& other) : UnkText_l7e1730() { CRntString_Assign(Str(), &other); }
    UnkText_l7e1730(const char* str, u32 length) : UnkText_l7e1730() { CRntString_AssignPrefix(Str(), str, length); }
    UnkText_l7e1730& operator=(const UnkText_l7e1730& other) {
        CRntString_Assign(Str(), other.Str());
        return *this;
    }
    // What follows the prefix in the name.
    static UnkText_l7e1730 WithoutPrefix(const CRntString& name, const CStrId& prefix) {
        u32 skipped = prefix.data->string.length;
        u32 length = name.length - skipped;
        return UnkText_l7e1730(name.data + skipped, length);
    }
    ~UnkText_l7e1730() {
        CRntString_Clear(Str());
        CRntString_Destroy(Str());
    }
};
static_assert(sizeof(UnkText_l7e1730) == 0xc8, "layout");

// A string id that can be moved from; its destructor releases in two steps, as CStrId::Reset does.
struct UnkMovableId_l7e1730 : StrIdBase {
    explicit UnkMovableId_l7e1730(const UnkText_l7e1730& text) : StrIdBase(BuiltOutOfLine()) {
        CStrId_ConstructFromRntString(this, *text.Str(), true);
    }
    UnkMovableId_l7e1730(UnkMovableId_l7e1730&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkMovableId_l7e1730() {
        if (StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

struct UnkIdVector_l7e1730 : CRntVector<UnkMovableId_l7e1730> {
    UnkIdVector_l7e1730() : CRntVector<UnkMovableId_l7e1730>(0xf) {}
    ~UnkIdVector_l7e1730() { Free(); }

    // Grows like PushBack and takes the id over.
    inline void Append(UnkMovableId_l7e1730&& id) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = GrownCapacity(n);
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        new (&data[count]) UnkMovableId_l7e1730(static_cast<UnkMovableId_l7e1730&&>(id));
        ++count;
    }
};

// The phases of a reaction, in the order a group holds their actions.
enum UnkPhase_l7e1730 { kRelax, kRelax2React, kReact, kReact2Relax, kPhaseCount };

// The object a resolved link points at: its class definition at +0x28.
struct UnkLinkedActor_l7e1730 {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* definition;  // 0x28
};

struct UnkLinkHandle_l7e1730 : base::RefCounted {
    UnkLinkedActor_l7e1730* target;  // 0x10
};

struct UnkLinkBase_l7e1730 {
    void** vtable = g_unk_7101a20998 + 2;
    OwnedErasedValueVector callbacks;  // 0x8
    u32 state;                         // 0x30: 1 not resolved yet, 2 resolved

    UnkLinkBase_l7e1730() {}
    ~UnkLinkBase_l7e1730() { vtable = g_unk_7101a20998 + 2; }
};

struct UnkLink_l7e1730 : UnkLinkBase_l7e1730 {
    base::CountedRef handle;  // 0x38

    UnkLink_l7e1730(const UnkLink_l7e1730& other) {
        state = 0;
        vtable = g_unk_7101a20950 + 2;
        handle.ptr = nullptr;
        handle.Set(other.handle.ptr);
        state = other.state;
        fn_710023b29c(&callbacks, &other.callbacks);
    }
    ~UnkLink_l7e1730() {
        vtable = g_unk_7101a20950 + 2;
        if (base::RefCounted* p = handle.ptr) {
            if (--p->ref_count == 0)
                p->Delete();
        }
    }
    // Resolves the link once (while its state is 1) and returns its target.
    UnkLinkedActor_l7e1730* Target() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(&callbacks);
                fn_7100234f78(&handle, reinterpret_cast<const base::CountedRef*>(&ref));
            }
            state = 2;
        }
        UnkLinkHandle_l7e1730* h = static_cast<UnkLinkHandle_l7e1730*>(handle.ptr);
        return h ? h->target : nullptr;
    }
};
static_assert(sizeof(UnkLink_l7e1730) == 0x40, "layout");

// An action of an action set, in the set's list.
struct UnkAction_l7e1730 {
    u8 pad_0x0[0x48];
    CStrId name;  // 0x48
    u8 pad_0x50[0x1d0 - 0x50];
    UnkAction_l7e1730* next;  // 0x1d0
};

struct UnkActionSet_l7e1730 : base::core::CAsset {
    u8 pad_0x58[0xa8 - 0x58];
    UnkAction_l7e1730* first_action;  // 0xa8
};
static_assert(sizeof(UnkActionSet_l7e1730) == 0xb0, "layout");

struct UnkActionSetRef_l7e1730 {
    UnkActionSet_l7e1730* ptr;

    UnkActionSetRef_l7e1730(const UnkActionSetRef_l7e1730& other) : ptr(other.ptr) {
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkActionSetRef_l7e1730() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

struct UnkCharClass_l7e1730 {
    u8 pad_0x0[0xd0];
    UnkActionSetRef_l7e1730* action_sets;  // 0xd0
    u8 pad_0xd8[0x8];
    u32 action_set_count;  // 0xe0
};

// The groups of one linked actor: the actions of a group are its relax, relax2react, react and react2relax ones.
struct UnkGroups_l7e1730 : CRntVector<UnkScenarioIdList_ovb0097> {
    ~UnkGroups_l7e1730() {
        if (data) {
            for (u32 i = 0; i < count; ++i)
                fn_71007e572c(&data[i], 0);
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

struct UnkScenario_l7e1730 {
    u8 pad_0x0[0xd8];
    CStrId relax;        // 0xd8
    CStrId relax2react;  // 0xe0
    CStrId react;        // 0xe8
    CStrId react2relax;  // 0xf0
    u8 pad_0xf8[0x108 - 0xf8];
    CRntVector<UnkLink_l7e1730> links;     // 0x108
    CRntVector<UnkGroups_l7e1730> groups;  // 0x130
    CRntVector<s32> current;               // 0x158
};
static_assert(__builtin_offsetof(UnkScenario_l7e1730, current) == 0x158, "layout");

bool CRntString_ContainsString(const CRntString* self, const CRntString* other);
UnkScenarioIdList_ovb0097* fn_71007e4df4(CRntVector<UnkScenarioIdList_ovb0097>* self);  // Appends an empty list.
void fn_71007e58a0(CRntVector<UnkGroups_l7e1730>* self, u32 n);                         // Sets the count.

static inline base::reflection::ReflectedObject* AsActorDef(base::reflection::ReflectedObject* object) {
    if (object)
        return fn_710009d50c(object->refl_GetDynamicClass(), fn_7100254b14()) ? object : nullptr;
    return nullptr;
}

static inline UnkCharClass_l7e1730* AsCharClass(base::reflection::ReflectedObject* object) {
    if (object)
        return fn_710009d50c(object->refl_GetDynamicClass(), fn_71011abbd4())
                   ? reinterpret_cast<UnkCharClass_l7e1730*>(object)
                   : nullptr;
    return nullptr;
}

// The id's string, counting the read.
static inline const CRntString& ReadString(const CStrId& id) {
    ++id.data->reads;
    return id.data->string;
}

static inline bool HasPrefix(const CRntString& name, const CStrId& prefix) {
    return CRntString_ContainsString(&name, &ReadString(prefix));
}

// The id at `index` of a group, which grows to hold it.
static inline CStrId& IdAt(UnkScenarioIdList_ovb0097* group, u32 index) {
    if (group->count <= index)
        fn_71007e572c(group, index + 1);
    return group->ids[index];
}

// Puts the first of `actions` whose name contains `ending` at `index` of the group.
static inline void AddMatching(UnkScenarioIdList_ovb0097* group, u32 index, const UnkIdVector_l7e1730& actions,
                               const UnkText_l7e1730& ending) {
    for (const UnkMovableId_l7e1730& movable : actions) {
        const CStrId& action = reinterpret_cast<const CStrId&>(movable);
        if (CRntString_ContainsString(&ReadString(action), ending.Str())) {
            IdAt(group, index) = action;
            break;
        }
    }
}

static inline UnkGroups_l7e1730& AddGroups(CRntVector<UnkGroups_l7e1730>& groups) {
    fn_71007e58a0(&groups, groups.count + 1);
    u32 n = groups.count;
    UnkGroups_l7e1730* end = &groups.data[n];
    return n ? end[-1] : *end;
}

static inline s32& AddIndex(CRntVector<s32>& indices) {
    u32 n = indices.count + 1;
    indices.Reserve(n);
    __builtin_memset(&indices.data[indices.count], 0, (u64)(n - indices.count) * sizeof(s32));
    indices.count = n;
    s32* end = &indices.data[n];
    return n ? end[-1] : *end;
}

void fn_71007e1730(UnkEventScenario_l7e2a88* scenario) {
    UnkScenario_l7e1730* self = reinterpret_cast<UnkScenario_l7e1730*>(scenario);
    self->groups.Clear();
    self->current.Clear();
    for (const UnkLink_l7e1730& source : self->links) {
        UnkLink_l7e1730 link(source);
        UnkLinkedActor_l7e1730* actor = link.Target();
        if (!actor)
            continue;
        UnkCharClass_l7e1730* char_class = AsCharClass(AsActorDef(actor->definition));
        UnkAnimationComponent* animation = reinterpret_cast<UnkAnimationComponent*>(fn_71007e4924(actor));
        if (!animation || !animation->field_0x40)
            continue;

        // The ending of the action now playing.
        const CRntString& playing = ReadString(*fn_7101177ae8(animation, 0xf4061ff25a2163d6));
        UnkText_l7e1730 playing_ending;
        if (playing.data && *playing.data) {
            if (HasPrefix(playing, self->relax2react))
                playing_ending = UnkText_l7e1730::WithoutPrefix(playing, self->relax2react);
            else if (HasPrefix(playing, self->react2relax))
                playing_ending = UnkText_l7e1730::WithoutPrefix(playing, self->react2relax);
            else if (HasPrefix(playing, self->react))
                playing_ending = UnkText_l7e1730::WithoutPrefix(playing, self->react);
            else if (HasPrefix(playing, self->relax))
                playing_ending = UnkText_l7e1730::WithoutPrefix(playing, self->relax);
        }

        UnkIdVector_l7e1730 lists[kPhaseCount];
        const UnkActionSetRef_l7e1730* sets_end = char_class->action_sets + char_class->action_set_count;
        for (const UnkActionSetRef_l7e1730* it = char_class->action_sets; it != sets_end; ++it) {
            UnkActionSetRef_l7e1730 set(*it);
            for (UnkAction_l7e1730* action = set.ptr->first_action; action; action = action->next) {
                UnkText_l7e1730 name(ReadString(action->name));
                if (HasPrefix(*name.Str(), self->relax2react))
                    lists[kRelax2React].Append(UnkMovableId_l7e1730(name));
                else if (HasPrefix(*name.Str(), self->react2relax))
                    lists[kReact2Relax].Append(UnkMovableId_l7e1730(name));
                else if (HasPrefix(*name.Str(), self->react))
                    lists[kReact].Append(UnkMovableId_l7e1730(name));
                else if (HasPrefix(*name.Str(), self->relax))
                    lists[kRelax].Append(UnkMovableId_l7e1730(name));
            }
        }

        UnkGroups_l7e1730& groups = AddGroups(self->groups);
        s32& current = AddIndex(self->current);
        current = -1;
        for (const UnkMovableId_l7e1730& movable : lists[kRelax]) {
            const CStrId& relax = reinterpret_cast<const CStrId&>(movable);
            UnkScenarioIdList_ovb0097* group = fn_71007e4df4(&groups);
            IdAt(group, kRelax) = relax;
            UnkText_l7e1730 ending = UnkText_l7e1730::WithoutPrefix(ReadString(relax), self->relax);
            if (!playing_ending.IsEmpty() &&
                fn_710007f120(reinterpret_cast<const UnkCompared_0x30*>(ending.Str()),
                              reinterpret_cast<const UnkCompared_0x30*>(playing_ending.Str())))
                current = groups.count - 1;
            AddMatching(group, kRelax2React, lists[kRelax2React], ending);
            AddMatching(group, kReact, lists[kReact], ending);
            AddMatching(group, kReact2Relax, lists[kReact2Relax], ending);
        }
    }
}

// From unit 2622 of tools/tu_map.py (0x7100fc71ac-0x7100fc7f6c, no class hint): the load request
// the user data's owner fills before it starts a scenario load (src/game/UnkUserDataOwner.cpp).
// Holds fn_7100fc7920 and fn_7100fc7500.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CRntString.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkTU2622.h"
#include "types.h"
#include "base/UnkVtableList.h"

using base::global::CRntString;

// A list of pointers in allocated nodes (src/game/CGameManager.cpp's UnkPtrList, as this unit
// reads it).
struct UnkPtrList;
struct UnkRequestListNode {
    void* value;
    UnkRequestListNode* next;
};

struct UnkRequestList : base::UnkVtableList<UnkRequestListNode> {
    ~UnkRequestList() {
        vtable = reinterpret_cast<void**>(g_unk_7101aa9ac0 + 0x10);
        Clear();
    }
};

// One request (0x208 bytes): the scenario's strings and the blackboards it is given.
struct UnkScenarioLoadEntry {
    CRntString scenario;  // 0x0
    CRntString name;      // 0x30
    CRntString project;   // 0x60
    CRntString s2;        // 0x90
    CRntString s3;        // 0xc0
    UnkRequestList blackboards;  // 0xf0
    CRntString c;         // 0x120
    u8 unk_0x150[0x88];
    CRntString field_0x1d8;

    inline ~UnkScenarioLoadEntry() {}
};
static_assert(sizeof(UnkScenarioLoadEntry) == 0x208, "UnkScenarioLoadEntry placeholder layout");

struct UnkScenarioLoadRequest {
    u32 kind;
    bool flag;
    void (*fn)();
    base::global::CRntVector<UnkScenarioLoadEntry> entries;  // 0x10
    bool pending;  // 0x38
};
static_assert(__builtin_offsetof(UnkScenarioLoadRequest, pending) == 0x38, "UnkScenarioLoadRequest placeholder layout");

// Adds an entry at the end and returns it.
UnkScenarioLoadEntry* fn_7100fc77b0(base::global::CRntVector<UnkScenarioLoadEntry>* entries);

// Copies the blackboard list into the entry's own list, which is cleared first.
static inline void CopyBlackboards(UnkScenarioLoadEntry* e, UnkPtrList* blackboards) {
    e->blackboards.Clear();
    for (const UnkRequestListNode* n = reinterpret_cast<const UnkRequestList*>(blackboards)->head; n; n = n->next) {
        auto* node = static_cast<UnkRequestListNode*>(
            e->blackboards.allocator->Allocate(sizeof(UnkRequestListNode), 8, e->blackboards.flags));
        if (!node)
            continue;
        node->value = n->value;
        node->next = nullptr;
        if (e->blackboards.count == 0) {
            e->blackboards.head = node;
            e->blackboards.tail = node;
            e->blackboards.count = 1;
        } else {
            e->blackboards.tail->next = node;
            node->next = nullptr;
            e->blackboards.tail = node;
            ++e->blackboards.count;
        }
    }
}

// Replaces the request with one entry built from the arguments and marks it pending.
void fn_7100fc7920(void* loader, u32 kind, const CRntString* scenario, const CRntString* name,
                   UnkPtrList* blackboards, bool a, void (*fn)(), const CRntString* c, CRntString* project,
                   CRntString* s2, CRntString* s3) {
    auto* self = static_cast<UnkScenarioLoadRequest*>(loader);
    self->flag = a;
    self->kind = kind;
    self->fn = fn;
    for (u64 i = 0; i < self->entries.count; ++i)
        self->entries.data[i].~UnkScenarioLoadEntry();
    self->entries.count = 0;
    UnkScenarioLoadEntry* e = fn_7100fc77b0(&self->entries);
    CRntString_Assign(&e->scenario, scenario);
    CRntString_Assign(&e->name, name);
    CopyBlackboards(e, blackboards);
    CRntString_Assign(&e->c, c);
    CRntString_Assign(&e->project, project);
    CRntString_Assign(&e->s2, s2);
    CRntString_Assign(&e->s3, s3);
    self->pending = true;
}

// Replaces the request with two entries, the first built from the arguments, the second from its own
// scenario and name only, and marks it pending (kind 6).
void fn_7100fc7500(UnkScenarioLoadRequest* self, const CRntString* scenario, const CRntString* name,
                   const CRntString* scenario2, const CRntString* name2, UnkPtrList* blackboards, void (*fn)(),
                   const CRntString* project, const CRntString* s2, const CRntString* s3) {
    self->kind = 6;
    self->flag = true;
    self->fn = fn;
    for (u64 i = 0; i < self->entries.count; ++i)
        self->entries.data[i].~UnkScenarioLoadEntry();
    self->entries.count = 0;

    UnkScenarioLoadEntry* e = fn_7100fc77b0(&self->entries);
    CRntString_Assign(&e->scenario, scenario);
    CRntString_Assign(&e->name, name);
    CopyBlackboards(e, blackboards);
    CRntString_Assign(&e->c, &g_empty_rnt_string);
    CRntString_Assign(&e->project, project);
    CRntString_Assign(&e->s2, s2);
    CRntString_Assign(&e->s3, s3);

    UnkScenarioLoadEntry* second = fn_7100fc77b0(&self->entries);
    CRntString_Assign(&second->scenario, scenario2);
    CRntString_Assign(&second->name, name2);
    second->blackboards.Clear();
    CRntString_Assign(&second->c, &g_empty_rnt_string);
    CRntString_Assign(&second->project, &g_empty_rnt_string);
    CRntString_Assign(&second->s2, &g_empty_rnt_string);
    CRntString_Assign(&second->s3, &g_empty_rnt_string);

    self->pending = true;
}

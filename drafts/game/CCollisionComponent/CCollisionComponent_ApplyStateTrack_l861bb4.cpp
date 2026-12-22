// CCollisionComponent's unit: applies a collider-state track to every record of the container: a record
// gains or loses the masks of the id lists that name it, and changed objects get the flags cleared and set.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkCollisionRecord.h"
#include "types.h"

using base::global::CStrId;

// The original's unit defines both, so the compiler knows they don't keep the flags' address; noescape
// says so here.
void fn_71008639a8(UnkCollisionContainer* self, const CStrId* id, const u32* __attribute__((noescape)) extra);
UnkCollisionObject* CCollisionComponent_AddFlagsToFirstObjectWithId(UnkCollisionContainer* self, const CStrId* id,
                                                                    const u32* __attribute__((noescape)) extra);

// A list of record ids and the flags it applies to them.
struct UnkCollisionIdMask_l861bb4 {
    base::global::CRntVector<base::UnkStrIdMember> ids;
    u8 pad_0x28[8];
    u32 mask;  // 0x30
    u8 pad_0x34[0xc];
};
static_assert(__builtin_offsetof(UnkCollisionIdMask_l861bb4, mask) == 0x30, "layout");
static_assert(sizeof(UnkCollisionIdMask_l861bb4) == 0x40, "layout");

struct UnkCollisionFlagRule_l861bb4 {
    UnkCollisionIdMask_l861bb4 add;
    UnkCollisionIdMask_l861bb4 remove;
};

struct UnkCollisionTrack_l861bb4 {
    u8 unk_0x0[0x20];
    UnkCollisionFlagRule_l861bb4 rules[3];
};

// The record's object as seen here: its flags (vf_0x58) and its name at +0x20.
struct UnkCollisionNode_l861bb4 {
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
    virtual u32 vf_0x58();
    u8 unk_0x8[0x18];
    CStrId name;  // 0x20
};

static inline UnkCollisionNode_l861bb4* Node(UnkCollisionContainer* self, u32 i) {
    return reinterpret_cast<UnkCollisionNode_l861bb4*>(fn_71007253b8(&self->records, i).field_0x28);
}

static inline bool Names(const UnkCollisionIdMask_l861bb4& list, const UnkCollisionRecord& record) {
    const base::UnkStrIdMember* ids = list.ids.data;
    for (u32 k = 0; k < list.ids.count; ++k) {
        if (ids[k] == record.field_0x8)
            return true;
    }
    return false;
}

static inline void Add(const UnkCollisionIdMask_l861bb4& list, const UnkCollisionRecord& record, u32& flags) {
    if (Names(list, record))
        flags = list.mask | flags;
}

static inline void Remove(const UnkCollisionIdMask_l861bb4& list, const UnkCollisionRecord& record, u32& flags) {
    if (Names(list, record))
        flags &= ~list.mask;
}

void fn_7100861bb4(UnkCollisionContainer* self, void* track) {
    UnkCollisionTrack_l861bb4* state = static_cast<UnkCollisionTrack_l861bb4*>(track);
    for (u32 i = 0; i < self->records.count; ++i) {
        u32 old = Node(self, i)->vf_0x58();
        u32 flags = static_cast<u32>(fn_71007253b8(&self->records, i).field_0x20);
        Add(state->rules[0].add, fn_71007253b8(&self->records, i), flags);
        Add(state->rules[1].add, fn_71007253b8(&self->records, i), flags);
        Add(state->rules[2].add, fn_71007253b8(&self->records, i), flags);
        Remove(state->rules[0].remove, fn_71007253b8(&self->records, i), flags);
        Remove(state->rules[1].remove, fn_71007253b8(&self->records, i), flags);
        Remove(state->rules[2].remove, fn_71007253b8(&self->records, i), flags);
        if (flags == old)
            continue;
        u32 lost = old & ~flags;
        fn_71008639a8(self, &Node(self, i)->name, &lost);
        CCollisionComponent_AddFlagsToFirstObjectWithId(self, &Node(self, i)->name, &flags);
    }
}

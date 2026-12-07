// Unit 2622: the copy assignment of the scenario load request's entry array (0x208-byte elements): destroy
// the old entries, reserve the other's capacity, append a copy of each. Names and layouts are placeholders.
#include "base/UnkVtableList.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "types.h"

using base::global::CRntString;

struct UnkEntry_b0235;
void fn_7100fc6fc0(UnkEntry_b0235* self, const UnkEntry_b0235* other);

struct UnkListNode_lfc7268 {
    void* value;
    UnkListNode_lfc7268* next;
};

struct UnkList_lfc7268 : base::UnkVtableList<UnkListNode_lfc7268> {
    ~UnkList_lfc7268() {
        vtable = reinterpret_cast<void**>(g_unk_7101aa9ac0 + 0x10);
        Clear();
    }
};

struct UnkEntry_lfc7268 {
    CRntString scenario;  // 0x0
    CRntString name;      // 0x30
    CRntString project;   // 0x60
    CRntString s2;        // 0x90
    CRntString s3;        // 0xc0
    UnkList_lfc7268 blackboards;  // 0xf0
    CRntString c;         // 0x120
    u8 unk_0x150[0x88];
    CRntString field_0x1d8;

    inline ~UnkEntry_lfc7268() {}
};
static_assert(sizeof(UnkEntry_lfc7268) == 0x208, "UnkEntry_lfc7268 layout");

struct alignas(8) UnkEntryRaw_lfc7268 {
    u8 raw[0x208];

    UnkEntryRaw_lfc7268(const UnkEntryRaw_lfc7268& other) {
        fn_7100fc6fc0(reinterpret_cast<UnkEntry_b0235*>(this), reinterpret_cast<const UnkEntry_b0235*>(&other));
    }
    inline ~UnkEntryRaw_lfc7268() { reinterpret_cast<UnkEntry_lfc7268*>(this)->~UnkEntry_lfc7268(); }
};

typedef base::global::CRntVector<UnkEntryRaw_lfc7268> UnkEntries_lfc7268;

void fn_7100fc7d94(base::global::CRntVector<UnkEntryRaw_lfc7268>* self, u32 capacity);

UnkEntries_lfc7268* fn_7100fc7268(UnkEntries_lfc7268* self, const UnkEntries_lfc7268* other) {
    if (self != other) {
        for (u64 i = 0; i < self->count; ++i)
            self->data[i].~UnkEntryRaw_lfc7268();
        self->count = 0;
        fn_7100fc7d94(self, other->capacity);
        for (const UnkEntryRaw_lfc7268 *it = other->data, *end = it + other->count; it != end; ++it) {
            u32 n = self->count;
            u32 capacity = self->capacity;
            if (capacity <= n && self->step != 0)
                capacity = (n / self->step + 1) * self->step;
            if ((s32)n >= (s32)capacity)
                for (;;) {
                }
            fn_7100fc7d94(self, capacity);
            new (&self->data[self->count]) UnkEntryRaw_lfc7268(*it);
            ++self->count;
        }
    }
    return self;
}

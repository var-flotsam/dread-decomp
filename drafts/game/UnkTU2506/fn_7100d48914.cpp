// Unit 2506, fn_7100d48914: files `member` under the group that `owner` heads in a table keyed by
// weak handles, creating the group first when the table has none, unless the group already holds it.
// Names and layouts are placeholders.
#include "game_s2/WeakHandle.h"

struct __attribute__((packed)) UnkHandleGroup_d48914 {
    u32 count;
    WeakHandle* items[128];
};
static_assert(sizeof(UnkHandleGroup_d48914) == 0x404, "layout");

struct UnkGroupTable_d48914 {
    UnkHandleGroup_d48914* groups;
    WeakHandle** keys;
    u32 count;
};

struct UnkGroupOwner_d48914 {
    u8 pad_0x0[0xc8];
    UnkGroupTable_d48914 table;
};
static_assert(__builtin_offsetof(UnkGroupOwner_d48914, table.count) == 0xd8, "layout");

void fn_7100d4b8f4(UnkGroupTable_d48914* table, WeakHandle** key, UnkHandleGroup_d48914* group);

struct UnkHeldRef_d48914 {
    WeakHandle* handle;

    explicit UnkHeldRef_d48914(WeakHandle* h) : handle(h) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkHeldRef_d48914() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
};

static inline UnkWeakTarget* TargetOf(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

static inline u32 FindKey(UnkGroupTable_d48914* table, WeakHandle* key) {
    u32 n = table->count;
    for (u32 i = 0; i < n; ++i) {
        if (TargetOf(table->keys[i]) == TargetOf(key))
            return i;
    }
    return n;
}

void fn_7100d48914(UnkGroupOwner_d48914* self, UnkWeakTarget* owner, UnkWeakTarget* member) {
    UnkGroupTable_d48914* table = &self->table;
    UnkHeldRef_d48914 key(GetWeakHandle(owner));
    u32 index = FindKey(table, key.handle);
    if (table->groups + index == table->groups + table->count) {
        UnkHandleGroup_d48914 fresh;
        fresh.count = 0;
        fn_7100d4b8f4(table, &key.handle, &fresh);
        for (u32 i = 0; i < fresh.count; ++i)
            ResetRef(&fresh.items[i]);
    }
    index = FindKey(table, key.handle);
    UnkHandleGroup_d48914* group = &table->groups[index];
    u32 slot;
    {
        UnkHeldRef_d48914 value(GetWeakHandle(member));
        u32 n = group->count;
        for (slot = 0; slot < n; ++slot) {
            if (TargetOf(group->items[slot]) == TargetOf(value.handle))
                break;
        }
    }
    if (group->count <= 0x7f && slot == group->count) {
        UnkHeldRef_d48914 added(GetWeakHandle(member));
        group->items[group->count] = nullptr;
        AssignRef(&group->items[group->count], added.handle);
        ++group->count;
    }
}

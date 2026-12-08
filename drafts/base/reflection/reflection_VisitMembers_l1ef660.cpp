// Unit 271 (base::reflection): looks up two types by their 64-bit ids in a registry's hash table and walks
// the members of one of them (which one by the flag), each visited against the other type's members.
// Names and layouts are placeholders.
#include "types.h"

extern "C" [[noreturn]] void __assert_fail(const char* expr, const char* file, int line, const char* func);

struct UnkMember_f660 {
    u8 pad_0x0[0x18];
};

struct UnkMemberList_f660 {
    UnkMember_f660* data;
    u32 count;
};

struct UnkType_f660 {
    u8 pad_0x0[0x10];
    UnkMemberList_f660 members;  // 0x10
};

// The walk's state: the type matched against, the caller's argument, that type's members and a position.
struct UnkMemberWalk_f660 {
    UnkType_f660* type;
    void* arg;
    UnkMemberList_f660* members;
    u32 count;
    u32 index;

    explicit UnkMemberWalk_f660(void* arg) : type(nullptr), arg(arg), members(nullptr), count(0), index(0) {}
    UnkMemberWalk_f660(UnkType_f660* type, void* arg)
        : type(type), arg(arg), members(&type->members), count(type->members.count), index(0) {}
};

void fn_71001f181c(UnkMemberWalk_f660* walk, UnkMember_f660* member);

struct UnkTypeNode_f660 {
    u64 id;
    UnkType_f660* type;
    u8 pad_0x10[0x10];
    UnkTypeNode_f660* bucket_next;  // 0x20
};

struct UnkTypeRegistry_f660 {
    u8 pad_0x0[0x118];
    UnkTypeNode_f660** buckets;  // 0x118
    u32 bucket_count;            // 0x120
    u32 bucket_capacity;         // 0x124

    UnkTypeNode_f660* Find(u64 id) const {
        if (bucket_count == 0)
            return nullptr;
        u32 i = ((u32)(id >> 32) ^ (u32)id) % bucket_capacity;
        if (bucket_count <= i)
            __assert_fail("i < m_iSize", "..\\Base/global/RntVector.h", 0x15b, "operator[]");
        UnkTypeNode_f660* const* bucket = &buckets[i];
        if (!bucket)
            return nullptr;
        UnkTypeNode_f660* node = *bucket;
        while (node && node->id != id)
            node = node->bucket_next;
        return node;
    }
};

static inline void VisitMembers(UnkType_f660* from, UnkMemberWalk_f660& walk) {
    UnkMember_f660* begin = from->members.data;
    UnkMember_f660* end = begin + from->members.count;
    for (UnkMember_f660* m = begin; m != end; ++m)
        fn_71001f181c(&walk, m);
}

bool fn_71001ef660(UnkTypeRegistry_f660* registry, bool reverse, u64 id_a, u64 id_b, void* arg) {
    UnkTypeNode_f660* a = registry->Find(id_a);
    UnkTypeNode_f660* b = registry->Find(id_b);
    if (a) {
        if (b) {
            if (reverse) {
                UnkMemberWalk_f660 walk(a->type, arg);
                VisitMembers(b->type, walk);
            } else {
                UnkMemberWalk_f660 walk(b->type, arg);
                VisitMembers(a->type, walk);
            }
        } else {
            if (reverse)
                return false;
            UnkMemberWalk_f660 walk(arg);
            VisitMembers(a->type, walk);
        }
    } else {
        if (!b || !reverse)
            return false;
        UnkMemberWalk_f660 walk(arg);
        VisitMembers(b->type, walk);
    }
    return true;
}

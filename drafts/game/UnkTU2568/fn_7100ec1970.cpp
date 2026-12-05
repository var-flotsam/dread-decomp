// Unit 2568: walks the links of a navigation cell, recursively, collecting the cells already visited
// and, for each link whose cell can't reach the origin directly, a candidate built from the link.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/UnkNavMeshManager.h"
#include "game/UnkTU2568.h"
#include "game/UnkTU356.h"
#include "game/UnkTU363.h"
#include "game/UnkTU373.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::math::CVector2D;

struct UnkCellData_ec1710;
struct UnkCandidates_ec1710;
struct UnkNavCellData_a1644;

bool fn_71002b361c(UnkNavCellData_a1644* data, u32 flags);
bool fn_71002b497c(UnkNavMeshReach_0x5038* tester, UnkNavCellData_a1644* from, UnkNavCellData_a1644* to, u32 flags,
                   u32 extra);
bool fn_71002b3c98(void* object);
char* fn_7100287904(char* p0, char* p1);

// One link of a cell: the cell it leads to and the point data a candidate is built from.
struct UnkNavLink_ec1970 {
    UnkCellData_ec1710* cell;
    u8 pad_0x8[0x28];
    u8 target[0x10];  // 0x30
};
static_assert(sizeof(UnkNavLink_ec1970) == 0x40, "UnkNavLink_ec1970 layout");

struct UnkNavCell_ec1970 {
    u8 pad_0x0[0x18];
    u8 timer[0xd8];            // 0x18
    UnkNavLink_ec1970* links;  // 0xf0
    u32 link_count;            // 0xf8
};
static_assert(__builtin_offsetof(UnkNavCell_ec1970, links) == 0xf0, "UnkNavCell_ec1970 layout");

// A candidate: its cell, its point and its distance (copied from a link's target by fn_7100287904).
struct UnkNavCandidate_ec1970 {
    u32 cell;
    f32 x;
    f32 y;
    f32 distance;

    explicit UnkNavCandidate_ec1970(u8* source) { fn_7100287904(reinterpret_cast<char*>(this), reinterpret_cast<char*>(source)); }
    UnkNavCandidate_ec1970(UnkNavCandidate_ec1970&& other)
        : cell(other.cell), x(other.x), y(other.y), distance(other.distance) {}
    ~UnkNavCandidate_ec1970() { fn_7100287954(reinterpret_cast<UnkMsg_b152*>(this)); }
};

// The manager, created on first use with its constructor (fn_7100ebf278) inlined.
inline UnkNavMeshManager* GetNavMeshManager() {
    UnkNavMeshManager* registry = g_unk_71726a4510;
    if (!registry) {
        registry = static_cast<UnkNavMeshManager*>(AllocateObject(0x62ec8, 0x3f));
        registry->navmesh = nullptr;
        fn_71002810b0(&registry->state);
        fn_71002b4934(&registry->reach);
        registry->field_0x62e38 = nullptr;
        registry->field_0x62e40 = nullptr;
        registry->field_0x62e30 = nullptr;
        registry->field_0x62e48 = 10;
        registry->field_0x62e4c = 0x57;
        registry->allocator = GetDefaultAllocator();
        fn_7100ebf2fc(&registry->pool, 100, 0, 0x57, nullptr);
        g_unk_71726a4510 = registry;
    }
    return registry;
}

void fn_7100ec1970(const CVector2D* start, UnkCellData_ec1710* data, base::global::CRntVector<void*>* tmp,
                   UnkCandidates_ec1710* out) {
    auto* origin = reinterpret_cast<UnkNavCellData_a1644*>(const_cast<CVector2D*>(start));
    auto* candidates = reinterpret_cast<base::global::CRntVector<UnkNavCandidate_ec1970>*>(out);
    UnkNavCell_ec1970* cell = reinterpret_cast<UnkNavCell_ec1970*>(data);

    void* visited = data;
    tmp->PushBack(visited);

    for (u32 i = 0; i < cell->link_count; ++i) {
        UnkNavLink_ec1970* link = &cell->links[i];
        UnkCellData_ec1710* next = link->cell;
        if (!next)
            continue;
        if (fn_710002fb70(reinterpret_cast<UnkNavCell_ec1970*>(next)->timer))
            continue;

        u32 n = tmp->count;
        u32 j;
        for (j = 0; j < n; ++j)
            if (tmp->data[j] == next)
                break;
        if (j != n)
            continue;

        if (fn_71002b3c98(next)) {
            fn_7100ec1970(start, next, tmp, out);
            continue;
        }

        // A cell the origin reaches directly, but not with the alternative check, is walked through.
        auto* target = reinterpret_cast<UnkNavCellData_a1644*>(next);
        UnkNavMeshManager* manager = GetNavMeshManager();
        if (fn_71002b361c(target, 0x1e) && fn_71002b361c(origin, 0x1e) &&
            fn_71002b497c(&manager->reach, target, origin, 0x1e, 0)) {
            manager = GetNavMeshManager();
            if (!(fn_71002b361c(target, 0x1e) && fn_71002b361c(origin, 0x1e) &&
                  fn_71002b497c(&manager->reach, target, origin, 0x1e, 1))) {
                fn_7100ec1970(start, next, tmp, out);
                continue;
            }
        }

        UnkNavCandidate_ec1970 candidate(link->target);
        candidates->EmplaceBack(static_cast<UnkNavCandidate_ec1970&&>(candidate));
    }
}

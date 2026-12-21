// UnkTU2506: bumps every group's walk counter, hands each member's payload to a visitor, then
// visits the plain member list with its flag cleared. Names and layouts are placeholders.
#include "game/UnkTU2510.h"
#include "types.h"

#pragma pack(push, 4)
struct UnkVisitMember {
    u8 pad_0x0[0x10];
    void* payload;
};

struct UnkVisitGroup {
    u8 pad_0x0[0x10];
    UnkVisitMember** members;  // 0x10
    u32 count;                 // 0x18
    u8 pad_0x1c[0x1c];
    u8 walking;                // 0x38
    u8 pad_0x39[3];
    u32 walkCount;             // 0x3c
    u8 pad_0x40[0x50];
};

struct UnkVisitOwner {
    u8 pad_0x0[0x58];
    u8 flag;                   // 0x58
    u8 pad_0x59[0x37];
    UnkVisitMember** members;  // 0x90
    u32 count;                 // 0x98
    u8 pad_0x9c[0x1c];
    u32 groupCount;            // 0xb8
    UnkVisitGroup groups[1];   // 0xbc
};

#pragma pack(pop)

struct UnkVisitArgs {
    u64* a;
    u32* b;
    u32* c;
    u16* d;
    f32* e;
    u64 f;
    u64 g;
};

void fn_7100d498fc(UnkVisitArgs* args, void* payload);
void fn_7100c78914(UnkVisitGroup* group);

void fn_7100d497b0(u64 g, UnkVisitOwner* owner, f32 e, u64 a, u16 d, u32 c, u32 b, u64 f) {
    UnkVisitArgs args{&a, &b, &c, &d, &e, f, g};

    UnkVisitGroup* group = owner->groups;
    UnkVisitGroup* end = group + owner->groupCount;
    for (; group != end; ++group) {
        ++group->walkCount;
        group->walking = 1;
        for (u32 i = 0; i < group->count; ++i) {
            UnkVisitMember* m = group->members[i];
            fn_7100d498fc(&args, m ? m->payload : nullptr);
        }
        fn_7100c78914(group);
    }

    u8 saved = owner->flag;
    owner->flag = 0;
    for (u32 i = 0; i < owner->count; ++i) {
        UnkVisitMember* m = owner->members[i];
        if (m && m->payload)
            fn_7100d498fc(&args, m->payload);
    }
    owner->flag = saved;
    if (saved)
        fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(owner));
}

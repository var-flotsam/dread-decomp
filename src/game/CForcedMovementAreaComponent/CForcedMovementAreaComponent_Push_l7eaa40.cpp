// CForcedMovementAreaComponent's unit: picks the area's push direction (+0xa0) from the player's movement when it
// is still zero, fixes it to +-1 for the two side modes, hands it to the movement, then gives the player's +0x1d8
// object a list of flag values.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CEmmyProtoAIComponent.h"
#include "game/CForcedMovementAreaComponent.h"
#include "game/UnkAbility.h"
#include "game/UnkFlagListS7.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2689.h"
#include "game/UnkTU437.h"
#include "game/UnkTU55.h"
#include "game/UnkVec3fOps.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::math::Vector3;


char* fn_71010dcc58(char* p0, u32 p1);

struct UnkAbilitySet;

// A 2D direction, assigned word by word as base::math::Vector3 is.
struct UnkDirection_l7eaa40 {
    f32 x, y;
    UnkDirection_l7eaa40() {}
    UnkDirection_l7eaa40(f32 x_, f32 y_) : x(x_), y(y_) {}
    UnkDirection_l7eaa40& operator=(const UnkDirection_l7eaa40& o) {
        reinterpret_cast<u32*>(this)[0] = reinterpret_cast<const u32*>(&o)[0];
        reinterpret_cast<u32*>(this)[1] = reinterpret_cast<const u32*>(&o)[1];
        return *this;
    }
};

// The player's own object as far as it is read here.
struct UnkForcedPlayer_l7eaa40 {
    u8 pad_0x0[0x2b0];
    void* field_0x2b0;
    u8 pad_0x2b8[0x28];
    UnkAbilitySet* abilities;  // 0x2e0
};

struct UnkForcedMoveInfo_l7eaa40 {
    u8 pad_0x0[0x10c];
    CVector3D field_0x10c;
};

// The movement object the area pushes.
struct UnkForcedTarget_l7eaa40 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x1d0];
    CVector3D field_0x1d8;
};

// The list of flag values of game/UnkFlagListS7.h, with the 8-byte alignment the stack shows here.
struct UnkForcedFlags_l7eaa40 {
    struct Node {
        u32 value;
        Node* next;
    };

    void** vtable;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;
    u32 flags;

    UnkForcedFlags_l7eaa40()
        : vtable(g_unk_7101a46040 + 2), count(0), head(nullptr), tail(nullptr), allocator(GetDefaultAllocator()),
          flags(0x13) {}
    ~UnkForcedFlags_l7eaa40() {
        vtable = g_unk_7101a46040 + 2;
        for (Node* n = head; n;) {
            Node* next = n->next;
            allocator->Free(n);
            n = next;
        }
    }

    void PushBack(const u32& value) {
        Node* n = static_cast<Node*>(allocator->Allocate(sizeof(Node), 8, flags));
        if (!n)
            return;
        n->value = value;
        n->next = nullptr;
        if (count == 0) {
            head = tail = n;
            count = 1;
        } else {
            tail->next = n;
            n->next = nullptr;
            tail = n;
            ++count;
        }
    }
};
static_assert(sizeof(UnkForcedFlags_l7eaa40) == 0x30, "layout");

struct UnkForcedOwner_l7eaa40 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
};

struct UnkForcedArea_l7eaa40 {
    u8 pad_0x0[0x18];
    UnkForcedOwner_l7eaa40* field_0x18;
    u8 pad_0x20[0x20];
    u32 mode;  // 0x40
    u8 pad_0x44[0x5c];
    UnkDirection_l7eaa40 field_0xa0;
};

struct UnkForcedActor_l7eaa40 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x170];
    void* field_0x1d8;
    u8 pad_0x1e0[0x10];
    UnkForcedMoveInfo_l7eaa40* field_0x1f0;
    u8 pad_0x1f8[8];
    UnkForcedTarget_l7eaa40* field_0x200;
};

template <class T>
static inline Vector3 Position(const T* object) {
    return Vector3(object->field_0x44, object->field_0x54, object->field_0x64);
}

static inline bool IsNearZero(f32 v) {
    const bool below = v - 0.001f <= 0.0f;
    return v + 0.001f >= 0.0f && below;
}

static inline bool Contains(const UnkForcedFlags_l7eaa40::Node* n, u32 value) {
    for (; n; n = n->next)
        if (n->value == value)
            return true;
    return false;
}

static inline void AddUnlessListed(UnkForcedFlags_l7eaa40& list, const UnkForcedFlags_l7eaa40& skip, u32 value) {
    if (!Contains(skip.head, value))
        list.PushBack(value);
}

struct UnkForcedAreaTouch_l7e9ee8;
struct UnkTouchPos_l7e9ee8;

void fn_71007eaa40(UnkForcedAreaTouch_l7e9ee8* area, UnkTouchPos_l7e9ee8* toucher) {
    auto* self = reinterpret_cast<UnkForcedArea_l7eaa40*>(area);
    auto* actor = reinterpret_cast<UnkForcedActor_l7eaa40*>(toucher);
    UnkForcedTarget_l7eaa40* target = actor->field_0x200;
    UnkForcedPlayer_l7eaa40* player = reinterpret_cast<UnkForcedPlayer_l7eaa40*>(fn_7100dec788(g_unk_7101d47310));
    if (UnkAbilitySet* abilities = player->abilities) {
        UnkAbility* ability = fn_71003012f8(abilities, fn_7100308c74());
        if (ability && fn_710009d50c(ability->vf_0x0(), fn_7100306914()) && fn_710030a7b8(ability))
            return;
    }
    if (player && player->field_0x2b0)
        fn_7100352b14(player->field_0x2b0, nullptr, 1);

    UnkDirection_l7eaa40* dir = &self->field_0xa0;
    if (dir->x - g_unk_7101647774 <= g_unk_7101647780.x && dir->x + g_unk_7101647774 >= g_unk_7101647780.x &&
        dir->y - g_unk_7101647774 <= g_unk_7101647780.y && dir->y + g_unk_7101647774 >= g_unk_7101647780.y) {
        bool grounded = false;
        if (target && fn_710009d50c(target->refl_GetDynamicClass(), fn_71009dda1c()))
            grounded = fn_71009e12d0(target);
        UnkDirection_l7eaa40 result(0.0f, 0.0f);
        UnkForcedMoveInfo_l7eaa40* info = actor->field_0x1f0;
        const bool moving = !IsNearZero(info->field_0x10c.x);
        if (!grounded && moving) {
            fn_710007b444(&result, reinterpret_cast<const UnkVec3*>(&info->field_0x10c));
        } else {
            if (target && fn_710009d50c(target->refl_GetDynamicClass(), fn_710093b204())) {
                UnkDirection_l7eaa40 projected;
                fn_710007b430(reinterpret_cast<CVector2D*>(&projected), &target->field_0x1d8);
                result = projected;
            } else {
                const Vector3 delta = Position(self->field_0x18) - Position(actor);
                fn_710007b444(&result, reinterpret_cast<const UnkVec3*>(&delta));
            }
        }
        self->field_0xa0 = UnkDirection_l7eaa40(result.x >= 0.0f ? 1.0f : -1.0f, 0.0f);
    }
    if (self->mode == 1)
        self->field_0xa0 = UnkDirection_l7eaa40(1.0f, 0.0f);
    else if (self->mode == 2)
        self->field_0xa0 = UnkDirection_l7eaa40(-1.0f, 0.0f);
    fn_71010db848(reinterpret_cast<UnkForcedMovementTarget_A5_b68*>(target),
                  reinterpret_cast<const base::global::CStrId*>(g_unk_717271fdd0), dir);

    void* grabbed = actor->field_0x1d8;
    UnkForcedFlags_l7eaa40 kept;
    kept.PushBack(0x4);
    kept.PushBack(0x10);
    kept.PushBack(0x100000);
    UnkForcedFlags_l7eaa40 list;
    AddUnlessListed(list, kept, 0x1);
    AddUnlessListed(list, kept, 0x2);
    AddUnlessListed(list, kept, 0x4);
    AddUnlessListed(list, kept, 0x10);
    AddUnlessListed(list, kept, 0x20);
    AddUnlessListed(list, kept, 0x40);
    AddUnlessListed(list, kept, 0x80);
    AddUnlessListed(list, kept, 0x100);
    AddUnlessListed(list, kept, 0x200);
    AddUnlessListed(list, kept, 0x400);
    AddUnlessListed(list, kept, 0x800);
    AddUnlessListed(list, kept, 0x1000);
    AddUnlessListed(list, kept, 0x2000);
    AddUnlessListed(list, kept, 0x4000);
    AddUnlessListed(list, kept, 0x8000);
    AddUnlessListed(list, kept, 0x10000);
    AddUnlessListed(list, kept, 0x20000);
    AddUnlessListed(list, kept, 0x40000);
    AddUnlessListed(list, kept, 0x80000);
    AddUnlessListed(list, kept, 0x100000);
    AddUnlessListed(list, kept, 0x200000);
    AddUnlessListed(list, kept, 0x400000);
    fn_71008724f8(grabbed, reinterpret_cast<unk_flag_list::UnkFlagListKey*>(g_unk_717271fdc8),
                  reinterpret_cast<unk_flag_list::UnkFlagList*>(&list), false, false, false, false);

    if (actor->field_0x200) {
        bool flag = fn_71007ea250(reinterpret_cast<UnkWeakTarget*>(self->field_0x18))
                        ? true
                        : fn_71004056fc(self->field_0x18) != nullptr;
        fn_71010dcc58(reinterpret_cast<char*>(actor->field_0x200), flag);
    }
}

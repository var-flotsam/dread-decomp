// Unit 2702 (CAIComponent): engages a target. With no current target the team manager is asked; with one, the
// new target takes its place unless engaged and not forced. Either way, when asked to check, the target must be
// among the candidates the component lists.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/CAttack.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU394.h"
#include "game_s2/UnkRefObject.h"
#include "types.h"

struct UnkActor;
struct UnkAttack_A2_b68;

struct UnkActorW_w {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0x230];
    void* field_0x278;
};
struct UnkTargetSelf_w;
struct UnkTargetVtbl_w {
    u8 pad_0x0[0x468];
    bool (*vf_0x468)(UnkTargetSelf_w* self, void* local, u32 id);
    void (*vf_0x470)(UnkTargetSelf_w* self, void* local, u32 id, bool flag);
};
struct UnkTargetSelf_w {
    UnkTargetVtbl_w* vtable;
    u8 pad_0x8[0x28];
    UnkActorW_w* actor;
    u8 pad_0x38[0x1140 - 0x38];
    u32 field_0x1140;
    u8 pad_0x1144[4];
    UnkAttack_A2_b68* field_0x1148;
    bool field_0x1150;
    u8 pad_0x1151[3];
    f32 field_0x1154;
    bool field_0x1158;
    u8 pad_0x1159[0xf];
    u8 field_0x1168[0x4a8];
    void* field_0x1610;
};

// One candidate of a query.
struct UnkCandidate_l0ffeb8 {
    void* target;
    UnkCandidate_l0ffeb8* next;
};

// The candidate query fn_71002c6f80 builds from the actor and the attack parameters.
struct UnkTargetQuery_l0ffeb8 {
    UnkRefObject* handle;  // 0x0
    f32 x;  // 0x8
    f32 y;  // 0xc
    u8 pad_0x10[0xb];
    bool field_0x1b;
    u8 pad_0x1c[0xc];
    void* vtable;  // 0x28
    u32 count;  // 0x30
    u8 pad_0x34[4];
    UnkCandidate_l0ffeb8* head;  // 0x38
    UnkCandidate_l0ffeb8* tail;  // 0x40
    base::IAllocator* allocator;  // 0x48
    u64 pad_0x50;

    UnkTargetQuery_l0ffeb8(UnkActorW_w* actor, void* params) {
        fn_71002c6f80(reinterpret_cast<UnkAttackQuery_ovb0115*>(this), reinterpret_cast<UnkActor*>(actor), params);
    }
    ~UnkTargetQuery_l0ffeb8() {
        vtable = g_unk_7101a21540 + 0x10;
        for (UnkCandidate_l0ffeb8* n = head; n;) {
            UnkCandidate_l0ffeb8* next = n->next;
            allocator->Free(n);
            n = next;
        }
        count = 0;
        head = nullptr;
        tail = nullptr;
        if (UnkRefObject* h = handle) {
            if (--h->ref_count == 0)
                h->vf_0x10();
        }
    }
};

bool fn_71011a6bc0(char* instance, UnkCancelOwner_ovb0128* owner, void* target);

static inline char* TeamManager() {
    char* instance = g_unk_71726b2398;
    if (!instance) {
        instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(instance);
        g_unk_71726b2398 = instance;
    }
    return instance;
}

static inline UnkCancelOwner_ovb0128* Owner(UnkTargetSelf_w* self) {
    return reinterpret_cast<UnkCancelOwner_ovb0128*>(self->actor);
}

// Whether `target` is among the candidates the component lists into `query`.
static inline bool IsCandidate(UnkTargetSelf_w* self, UnkTargetQuery_l0ffeb8* query, void* target) {
    if (self->field_0x1610)
        self->vtable->vf_0x468(self, query, self->field_0x1140);
    for (UnkCandidate_l0ffeb8* n = query->head; n; n = n->next) {
        if (n->target == target)
            return true;
    }
    return false;
}

// Takes `target` as the one to attack: through the team manager when there is none yet, in place of the
// current one when not engaged or forced.
static inline bool TryEngage(UnkTargetSelf_w* self, void* target, bool force, bool check) {
    UnkTargetQuery_l0ffeb8 query(self->actor, self->field_0x1168);
    query.x = -1.0f;
    query.y = -1.0f;
    query.field_0x1b = false;
    if (!self->field_0x1148) {
        if (check && !IsCandidate(self, &query, target))
            return false;
        return fn_71011a6bc0(TeamManager(), Owner(self), target);
    }
    if (self->field_0x1150 && !force)
        return false;
    if (check && !IsCandidate(self, &query, target))
        return false;
    self->field_0x1148 = static_cast<UnkAttack_A2_b68*>(target);
    self->field_0x1158 = false;
    self->field_0x1150 = true;
    return true;
}

bool fn_71010ffeb8(UnkTargetSelf_w* self, void* target, bool force, bool check) {
    if (target && TryEngage(self, target, force, check)) {
        self->field_0x1150 = true;
        return true;
    }
    if (self->field_0x1148 && force)
        fn_71011a75f0(TeamManager(), Owner(self));
    return false;
}

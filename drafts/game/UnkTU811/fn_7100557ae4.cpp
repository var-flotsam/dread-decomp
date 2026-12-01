// UnkTU811 (CEmmyAIComponent's unit): fn_7100557ae4 restarts the E.M.M.I. when it starts hunting: resets its
// state, counts the encounter in the blackboard, clears the alerts and the sightings, queues the effects and, when
// the player's actor can be seen from the target's, aims the owner at it. Names and layouts are placeholders.
#include <new>

#include "base/UnkRefHandle.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CFXComponent.h"
#include "game/CEnemyMovement.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU365.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game/UnkTypedValue.h"
#include "game_s2/UnkWeakHandle.h"
#include "types.h"

using base::global::CStrId;

extern CStrId g_unk_71726e1fa0 __attribute__((visibility("hidden")));

void fn_7100540810(void* self, bool flag);
void fn_7100558394(void* self);
void fn_7100da9990(UnkManager_71726af468* self, bool, bool, bool);
void fn_71000166c8(void* out, const char* path, bool flag);
void fn_71011aa898(UnkModelManager* self, void* path);
void fn_7100773c88(void* a, void* owner);
f32 fn_7100977c88(void* a, void* b);
void fn_71005084dc(void* owner, void* query, f32 a, f32 b, f32 c, f32 d, bool flag, void* out);

struct UnkTarget_l557ae4 {
    u8 pad_0x0[0x10];
    void* field_0x10;
    u8 pad_0x18[0x30 - 0x18];
    struct UnkTrackerView {
        virtual void vf_0x0();
    }* dummy;
};

struct UnkLinkTarget_l557ae4 {
    u8 pad_0x0[0x10];
    UnkLinkTarget_l557ae4* object;  // 0x10
};

// A link in an entry: resolved once, while its state is 1.
struct UnkLink_l557ae4 {
    u8 pad_0x0[0x28];
    u32 state;  // 0x28
    u8 pad_0x2c[4];
    base::UnkRefHandle handle;  // 0x30

    void Resolve() {
        if (state == 1) {
            {
                UnkRefPtr ref = fn_710023b580(this);
                fn_7100234f78(&handle, reinterpret_cast<const base::UnkRefHandle*>(&ref));
            }
            state = 2;
        }
    }
    UnkLinkTarget_l557ae4* Target() { return reinterpret_cast<UnkLinkTarget_l557ae4*>(handle.ptr); }
};

struct UnkEntry_l557ae4 {
    u8 pad_0x0[0x10];
    UnkLink_l557ae4 first;  // 0x10
    u8 pad_0x40[0x50 - 0x40];
    UnkLink_l557ae4 second;  // 0x50
};

struct UnkView_l557ae4 {
    u8 pad_0x0[0x44];
    f32 x;
    u8 pad_0x48[0xc];
    f32 y;
    u8 pad_0x54[0xc];
    f32 z;
};

struct UnkOwner_l557ae4 {
    u8 pad_0x0[0x218];
    void* field_0x218;
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x280 - 0x228];
    UnkWorld* effects;  // 0x280
};

struct UnkBase_l557ae4 {
    void* field_0x0;
    u8 pad_0x8[0xe10 - 0x8];
    bool flag_0xe10;
    bool flag_0xe11;
    u8 pad_0xe12[0x10e0 - 0xe12];
    UnkEntry_l557ae4** entries;  // 0x10e0
    u32 entry_count;             // 0x10e8
};

struct UnkQuery_l557ae4 {
    bool found;
    u8 pad_0x1[3];
    f32 pos[3];  // 0x4
    u8 pad_0x10[0x88 - 0x10];
};

struct UnkEmmyAI_l557ae4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkOwner_l557ae4* owner;  // 0x30
};

struct UnkGameManagerData_l557ae4 {
    u8 pad_0x0[0x968];
    CBlackboard blackboard;
};

static inline const CStrId& IdTableKey(u32 offset) {
    return *reinterpret_cast<const CStrId*>(GameManagerIdTable().pad_0x0 + offset);
}

static inline UnkQualifiedId& Qid(UnkPropertyEx<>& item) {
    UnkQualifiedId& qid = reinterpret_cast<UnkQualifiedId&>(item.field_0x10);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, reinterpret_cast<UnkIdSource*>(&item), base::global::CStrId::Empty());
    return qid;
}

template <class R, class... A>
static inline R CallVf(void* object, u32 offset, A... args) {
    void** vtable = *reinterpret_cast<void***>(object);
    return reinterpret_cast<R (*)(void*, A...)>(vtable[offset / 8])(object, args...);
}

void fn_7100557ae4(UnkEmmyAI_l557ae4* self) {
    UnkBase_l557ae4* base = reinterpret_cast<UnkBase_l557ae4*>(reinterpret_cast<u8*>(self) + 0x29558);
    fn_7100540810(self, true);
    *reinterpret_cast<u32*>(reinterpret_cast<u8*>(self) + 0x29eec) = 1;
    fn_710002fa90(reinterpret_cast<u8*>(self) + 0x29418);
    fn_710002fa90(reinterpret_cast<u8*>(self) + 0x29350);
    fn_710117ab64(self->owner->animation, false, &g_unk_71726e1fa0);
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(fn_71000839a0(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    fn_7100da9990(manager, false, true, true);
    if (!base->flag_0xe11)
        return;
    base::global::CFilePathStrId path("actors/weapons/specialrocket/fx/specialrocket_ex", true);
    UnkModelManager* models = g_unk_71726b0cd8;
    if (!models) {
        models = static_cast<UnkModelManager*>(fn_71000839a0(0x1e8, 0x3f));
        fn_71011a870c(models);
        g_unk_71726b0cd8 = models;
    }
    fn_71011aa898(models, &path);
    if (base->field_0x0) {
        if (void* target = *reinterpret_cast<void**>(static_cast<u8*>(base->field_0x0) + 0x10))
            fn_7100773c88(target, self->owner);
    }
    CallVf<void>(self, 0x830);

    s32 count = 0;
    CBlackboard* blackboard = &reinterpret_cast<UnkGameManagerData_l557ae4*>(g_unk_7101d47310)->blackboard;
    {
        const CStrId& section = IdTableKey(0x1150);
        UnkQualifiedId& name = Qid(g_unk_71727593f8);
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
            fn_7100395a30(s, &name, &count);
    }
    ++count;
    {
        const CStrId& section = IdTableKey(0x1150);
        UnkQualifiedId& name = Qid(g_unk_71727593f8);
        if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
            if (!blackboard->field_0xe8) {
                UnkTypedValue v;
                v.type = base::reflection::ValueType<s32>();
                v.value = &count;
                fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&name), &v);
            }
        }
    }
    fn_7100544a34(reinterpret_cast<UnkEmmyActor_b55*>(self), reinterpret_cast<char*>(&CStrId::Empty()), true);
    fn_7100540dd0(reinterpret_cast<char*>(self));
    u8* alerts = reinterpret_cast<u8*>(self) + 0x14780;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(self) + 0x14760) = 0;
    *reinterpret_cast<u64*>(reinterpret_cast<u8*>(self) + 0x14768) = 0;
    if (alerts[0x400]) {
        alerts[0x400] = 0;
        if (!fn_710009d50c(CallVf<const base::reflection::CType*>(self, 0), fn_71004fa488()))
            fn_7100552324(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self));
    }
    CallVf<void, bool>(alerts, 0x20, false);
    fn_710054715c(reinterpret_cast<UnkRecord_54715c*>(reinterpret_cast<u8*>(self) + 0x14b60),
                  reinterpret_cast<UnkRecord_54715c*>(reinterpret_cast<u8*>(self) + 0x14b40));
    *reinterpret_cast<u32*>(alerts + 0x3c8) = 0;
    CallVf<void>(self, 0x7d0);
    if (*reinterpret_cast<bool*>(*reinterpret_cast<u8**>(reinterpret_cast<u8*>(self) + 0x29558 + 0x988) + 0x610)) {
        UnkWorld* world = self->owner->effects;
        fn_710114fe8c(world, 0x7ff940855c402436ull, 0, 0);
        fn_710114fe8c(world, 0xe83eac0c8c30776cull, 0, 0);
        fn_710114fe8c(world, 0xaf057066b81fccd4ull, 0, 0);
    }
    fn_7100558394(self);
    void* movement = self->owner->field_0x218;
    if (movement && fn_71010cc3a4(movement) == 4)
        fn_7100974798(reinterpret_cast<UnkUnit1444_Event*>(static_cast<u8*>(movement) + 0x17a0), 1);

    UnkOwner* player = fn_7100defcd4(g_unk_7101d47310);
    void* target = player ? *reinterpret_cast<void**>(reinterpret_cast<u8*>(player) + 0x200) : nullptr;
    if (movement && target) {
        void* aim = CallVf<void*>(movement, 0x2a8);
        if (target && aim) {
            f32 a = fn_7100977c88(target, CallVf<void*>(target, 0x2a8));
            f32 b = fn_7100977c88(movement, aim);
            UnkQuery_l557ae4 query;
            __builtin_memset(&query, 0, sizeof(query));
            UnkView_l557ae4* view = reinterpret_cast<UnkView_l557ae4*>(self->owner);
            query.pos[0] = view->x;
            query.pos[1] = view->y;
            query.pos[2] = view->z;
            for (u32 i = 0; i < base->entry_count; ++i) {
                UnkEntry_l557ae4* e = base->entries[i];
                e->second.Resolve();
                if (!e->second.Target() || !e->second.Target()->object)
                    continue;
                e = base->entries[i];
                e->first.Resolve();
                if (!e->first.Target() || !e->first.Target()->object)
                    continue;
                e = base->entries[i];
                e->second.Resolve();
                if (!*(reinterpret_cast<u8*>(e->second.Target()->object) + 0x1b4))
                    continue;
                e = base->entries[i];
                e->second.Resolve();
                UnkLinkTarget_l557ae4* t = e->second.Target();
                UnkTracker* tracker = fn_710028aca8(t ? t->object : nullptr);
                if (!tracker)
                    continue;
                void* handler = *reinterpret_cast<void**>(reinterpret_cast<u8*>(tracker) + 0x30);
                if (!handler)
                    continue;
                base::math::CVector3D v = {view->x, view->y, view->z};
                base::math::CVector2D out;
                fn_710007b430(&out, &v);
                if (!CallVf<bool, base::math::CVector2D*>(handler, 0x50, &out))
                    continue;
                e = base->entries[i];
                e->first.Resolve();
                UnkView_l557ae4* found = reinterpret_cast<UnkView_l557ae4*>(e->first.Target()->object);
                query.pos[0] = found->x;
                query.pos[1] = found->y;
                query.pos[2] = found->z;
                break;
            }
            fn_71005084dc(self->owner, &query, b, a, -3.0f, 150.0f, false, nullptr);
            if (query.found) {
                CallVf<void, void*, bool>(self->owner, 0xd0, &query.pos, true);
                CallVf<void, void*, bool>(target, 0xd0, &query.pos, true);
            }
        }
    }
    u64 zero[3] = {0x3fc90fdb00000000ull, 0, 0};
    CallVf<void, void*, bool>(self->owner, 0xd8, zero, true);
    if (base->flag_0xe10) {
        base->flag_0xe10 = false;
        bool arg = true;
        fn_71000303c0(reinterpret_cast<base::UnkDeferredSet<base::UnkDeferredCallback<bool>>*>(
                          reinterpret_cast<u8*>(g_unk_7101d47310) + 0x1fa8),
                      &arg);
    }
}

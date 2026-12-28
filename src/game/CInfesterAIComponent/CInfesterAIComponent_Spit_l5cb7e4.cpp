// CInfesterAIComponent's unit: spawns the Infester's projectile (a belly mine or a ball), places it at the
// owner's launch node (else the owner's position) and hands it the owner.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CInfesterAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CScenario.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2729.h"
#include "game/UnkTU344.h"
#include "types.h"

using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkInfesterAI_b57a3;

struct alignas(8) UnkPowerUpLifeType_b52 {
    u32 id;
};

// The name of the owner's node the projectile starts at.
extern const char g_unk_710164a110[] __attribute__((visibility("hidden")));

char* fn_710057c3c8(char* p0, char* p1);  // CFulmiteBellyMineAIComponent: sets its spawner
char* fn_71005cf028(char* p0, char* p1);  // CInfesterBallAIComponent: sets its spawner

struct UnkSpawnedAI_l5cb7e4 : ReflectedObject {
    void vf_0x508() {
        reinterpret_cast<void (*)(UnkSpawnedAI_l5cb7e4*)>((*reinterpret_cast<void***>(this))[0x508 / 8])(this);
    }
};

struct UnkInfesterSpit_l5cb7e4 {
    u32 field_0x0;
    u8 pad_0x4;
    bool field_0x5;
    u8 pad_0x6[3];
    bool field_0x9;
    u8 pad_0xa[0x18 - 0xa];
    UnkActor* projectile;  // 0x18
};

struct UnkInfesterSpitAI_l5cb7e4 {
    u8 pad_0x0[0x30];
    UnkActor* owner;
    u8 pad_0x38[0x146d8 - 0x38];
    UnkInfesterSpit_l5cb7e4 spit;  // 0x146d8
};

// The type of definition the factory is asked for, passed by value.
struct alignas(8) UnkDefTypeArg {
    u32 id;

    explicit UnkDefTypeArg(u32 i) : id(i) {}
    UnkDefTypeArg(const UnkDefTypeArg& o) : id(o.id) {}
};

// The text of `name`, counted as a read.
inline const char* UnkReadName(const CStrId& name) {
    ++name.data->reads;
    return reinterpret_cast<const char*>(&name.data->String());
}

// Asks the factory for the actor definition `name`, whose text is `path`.
inline ReflectedObject* UnkSpawnByName(UnkActorDefFactory* factory, const char* path, CStrId* name,
                                       UnkDefTypeArg type) {
    return reinterpret_cast<ReflectedObject*>(
        fn_710119438c(factory, path, name, reinterpret_cast<const UnkPowerUpLifeType_b52&>(type), nullptr));
}

inline UnkActor* UnkAsEntity(ReflectedObject* object) {
    return object && fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20())
               ? reinterpret_cast<UnkActor*>(object)
               : nullptr;
}

template <const base::reflection::CClass* (*Class)()>
inline char* UnkAsAI(ReflectedObject* ai) {
    return ai && fn_710009d50c(ai->refl_GetDynamicClass(), Class()) ? reinterpret_cast<char*>(ai) : nullptr;
}

inline Vector3 UnkTranslation(const UnkActor* actor) {
    return Vector3(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

void fn_71005cb7e4(UnkInfesterSpitAI_l5cb7e4* self, bool mine) {
    UnkInfesterSpit_l5cb7e4* spit = &self->spit;
    spit->field_0x0 = 0;
    fn_71005cb6b4(reinterpret_cast<UnkInfesterAI_b57a3*>(self), true);
    spit->field_0x5 = false;
    UnkActor* projectile;
    if (mine) {
        CStrId name("fulmitebellymine", true);
        projectile = UnkAsEntity(
            UnkSpawnByName(g_unk_71726a0220, UnkReadName(name), &name, UnkDefTypeArg(g_unk_7172a0ba4c)));
    } else {
        CStrId name("infesterball", true);
        projectile = UnkAsEntity(
            UnkSpawnByName(g_unk_71726a0220, UnkReadName(name), &name, UnkDefTypeArg(g_unk_7172a0ba4c)));
    }
    if (!projectile)
        return;
    spit->projectile = projectile;
    spit->field_0x9 = true;

    Vector3 position = UnkTranslation(self->owner);
    base::math::Matrix44 node;
    for (u32 i = 0; i < 16; ++i)
        node.m[i] = 0.0f;
    node.m[15] = 1.0f;
    node.m[10] = 1.0f;
    node.m[5] = 1.0f;
    node.m[0] = 1.0f;
    if (fn_71011735e8(static_cast<UnkEntity*>(self->owner->field_0x228), g_unk_710164a110, &node, 0))
        position = Vector3(node.m[3], node.m[7], node.m[11]);
    projectile->vf_0xd0(&position, true);
    fn_71011a2770(g_unk_7101d47310->field_0x608, projectile);

    auto* ai = static_cast<UnkSpawnedAI_l5cb7e4*>(projectile->field_0x240);
    if (mine)
        fn_710057c3c8(UnkAsAI<fn_710057c144>(ai), reinterpret_cast<char*>(self->owner));
    else
        fn_71005cf028(UnkAsAI<fn_71005ceda4>(ai), reinterpret_cast<char*>(self->owner));
    if (ai)
        ai->vf_0x508();
}

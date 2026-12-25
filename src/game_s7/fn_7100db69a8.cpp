// Reflection fields of CBossRushManager::CTunableBossRushManager (the boss rush survival
// configuration): loop and per-boss debug-time members, then the tunable's registration.
// Written from the refl_attrs draft; the two type getters live in this class's translation unit.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkTunableRegistry.h"
#include "game/UnkTU2544.h"
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::CVariable;
using base::reflection::CFunction;
using base::reflection::UnkTunable;
using base::reflection::UnkTunableRegistry;
extern bool g_unk_71727bd260;
// Both getters are defined in this class's translation unit, so the original calls them and then
// passes their known return value.
extern const base::reflection::CType g_unk_71727bdbb8 __attribute__((visibility("hidden")));
extern const base::reflection::CType g_unk_71727bdcf0 __attribute__((visibility("hidden")));
struct UnkTunable_71727bd078;
void fn_7100db78b4(UnkTunableRegistry* registry, UnkTunable* obj, const char* name);

void fn_7100db69a8(CClass* cls) {
    if (g_unk_71727bd260)
        return;
    g_unk_71727bd260 = true;
    if (!cls)
        return;
    CVariable* field0 = AddReflectedField(cls, CStrId("bBossRushGameOverEnabled", true), base::reflection::ValueType<bool>(), 0x21, -1, -1);
    field0->attrs.Add<bool>(base::reflection::attr::DefaultValue(), false);
    CVariable* field1 = AddReflectedField(cls, CStrId("fDeathAddedTime", true), base::reflection::ValueType<f32>(), 0x24, -1, -1);
    field1->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 15.0f);
    CVariable* field2 = AddReflectedField(cls, CStrId("fSurvivalInitialTime", true), base::reflection::ValueType<f32>(), 0x28, -1, -1);
    field2->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 300.0f);
    CVariable* field3 = AddReflectedField(cls, CStrId("fSurvivalInitialLife", true), base::reflection::ValueType<f32>(), 0x2c, -1, -1);
    field3->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 599.0f);
    CVariable* field4 = AddReflectedField(cls, CStrId("fSurvivalInitialMissiles", true), base::reflection::ValueType<f32>(), 0x30, -1, -1);
    field4->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 90.0f);
    CVariable* field5 = AddReflectedField(cls, CStrId("iSurvivalMaxLoops", true), base::reflection::ValueType<s32>(), 0x34, -1, -1);
    field5->attrs.Add<s32>(base::reflection::attr::DefaultValue(), 10);
    CVariable* field6 = AddReflectedField(cls, CStrId("oLoop0", true), (fn_7100db5c98(), &g_unk_71727bdbb8), 0x38, -1, -1);
    CVariable* field7 = AddReflectedField(cls, CStrId("oLoop1", true), (fn_7100db5c98(), &g_unk_71727bdbb8), 0x58, -1, -1);
    CVariable* field8 = AddReflectedField(cls, CStrId("oLoop2", true), (fn_7100db5c98(), &g_unk_71727bdbb8), 0x78, -1, -1);
    CVariable* field9 = AddReflectedField(cls, CStrId("oLoop3", true), (fn_7100db5c98(), &g_unk_71727bdbb8), 0x98, -1, -1);
    CVariable* field10 = AddReflectedField(cls, CStrId("oCorpiusDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0xb8, -1, -1);
    CVariable* field11 = AddReflectedField(cls, CStrId("oKraidDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0xd0, -1, -1);
    CVariable* field12 = AddReflectedField(cls, CStrId("oArtariaCUDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0xe8, -1, -1);
    CVariable* field13 = AddReflectedField(cls, CStrId("oDrogygaDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x100, -1, -1);
    CVariable* field14 = AddReflectedField(cls, CStrId("oStrongRCSDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x118, -1, -1);
    CVariable* field15 = AddReflectedField(cls, CStrId("oEscueDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x130, -1, -1);
    CVariable* field16 = AddReflectedField(cls, CStrId("oExperimentNo57DebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x148, -1, -1);
    CVariable* field17 = AddReflectedField(cls, CStrId("oStrongRCSx2DebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x160, -1, -1);
    CVariable* field18 = AddReflectedField(cls, CStrId("oGolzunaDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x178, -1, -1);
    CVariable* field19 = AddReflectedField(cls, CStrId("oEliteCSDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x190, -1, -1);
    CVariable* field20 = AddReflectedField(cls, CStrId("oFereniaCUDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x1a8, -1, -1);
    CVariable* field21 = AddReflectedField(cls, CStrId("oRavenBeakDebugTime", true), (fn_7100db6424(), &g_unk_71727bdcf0), 0x1c0, -1, -1);
    CVariable* field22 = AddReflectedField(cls, CStrId("iDebugSurvivalInitialBoss", true), base::reflection::ValueType<s32>(), 0x1d8, -1, -1);
    field22->attrs.Add<s32>(base::reflection::attr::DefaultValue(), 1);
    CVariable* field23 = AddReflectedField(cls, CStrId("fDebugSurvivalRemainingTime", true), base::reflection::ValueType<f32>(), 0x1dc, -1, -1);
    field23->attrs.Add<f32>(base::reflection::attr::DefaultValue(), 0.0f);
    CVariable* field24 = AddReflectedField(cls, CStrId("iDebugSurvivalLoop", true), base::reflection::ValueType<s32>(), 0x1e0, -1, -1);
    field24->attrs.Add<s32>(base::reflection::attr::DefaultValue(), 0);
    UnkTunableRegistry* registry = g_tunable_manager;
    if (!registry) {
        registry = static_cast<UnkTunableRegistry*>(AllocateObject(0x58, 0x3f));
        CTunableManager_Construct(registry);
        g_tunable_manager = registry;
    }
    fn_7100db78b4(registry, &reinterpret_cast<UnkTunable&>(g_unk_71727bd078), "");
}

// CAbilityEnergyWave's unit (tools/tu_map.py): ends an effect of a world (the player's by default), at once
// or fading it out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkNamedRegistry.h"
#include "base/global/CRntVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAbility.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CFXComponent.h"
#include "game/CGrabComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2553.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::UnkReflValue;

struct UnkSelf;
struct UnkOwner;
struct UnkObject;
struct UnkComponent;
struct UnkPlayer;
struct UnkWorld;
struct UnkEntry;
struct UnkLifeComponent;
struct UnkSamusGunComponent;
struct UnkScriptCaller;
struct UnkSmLockon_A1_b64;
struct UnkSmAbility3_A2_b63;
struct UnkAbilityC_A2_b69;
struct UnkStruct_71002fda50;
struct UnkWaveChild_A2_b72;
struct UnkStateObject;
struct UnkEnergyWaveCompA_b49;
struct UnkEnergyWaveCompB_b49;
struct UnkEnergyWaveObject_b49;
struct UnkEnergyWaveFxComp_b49;

struct UnkPart;
void fn_71002078e4(void* fade, f32 duration, f32 to, f32 from, bool start, bool off_at_end);

struct UnkEnergyWavePart_ovb22 {
    u8 pad_0x0[0xb];
    u8 kind;  // 0xb
    u8 pad_0xc[0x1c];
    u8 fade[0xf9];  // 0x28
    bool active;    // 0x121
};

struct UnkEnergyWavePlayer_ovb22 {
    u8 pad_0x0[0x280];
    UnkObject* world;  // 0x280
};

// Ends the effect `hash` of `world` (the player's by default): at once, or, with `fade_out`, by the effect's
// kind: one kind (fn_710114e668) is told to stop (fn_7100146e60), the other (fn_710114e680) fades out over 0.15.
void fn_7100301600(void* self, u64 hash, bool fade_out, UnkObject* world) {
    if (!world)
        world = reinterpret_cast<UnkEnergyWavePlayer_ovb22*>(fn_7100defcd4(g_unk_7101d47310))->world;
    if (!fade_out) {
        fn_710114fe8c(reinterpret_cast<UnkWorld*>(world), hash, 0, 0);
        return;
    }
    auto* part = reinterpret_cast<UnkEnergyWavePart_ovb22*>(fn_7101152b90(reinterpret_cast<UnkWorld*>(world), hash));
    if (part && fn_710114e668(world, part->kind) && part->active)
        fn_7100146e60(reinterpret_cast<UnkSwitchObject*>(part), false);
    part = reinterpret_cast<UnkEnergyWavePart_ovb22*>(fn_7101152b90(reinterpret_cast<UnkWorld*>(world), hash));
    if (part && fn_710114e680(world, part->kind) && part->active)
        fn_71002078e4(part->fade, 0.15f, 0.0f, 1.0f, true, true);
}

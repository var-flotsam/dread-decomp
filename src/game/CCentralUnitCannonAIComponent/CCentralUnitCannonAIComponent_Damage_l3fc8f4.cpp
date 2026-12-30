// CCentralUnitCannonAIComponent's unit (tools/tu_map.py): the cannon beam's damage set-up for a request. After the base
// step, the request's id (+0xb8) becomes the damage name of the area kind at +0x146cc (caves, magma, lab, forest,
// sanctuary) and its value the matching tunable; with the flag at +0x146d0 set the value is then cleared.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CCharClassAttackComponent.h"
#include "game/UnkTU1370.h"
#include "game/UnkTU2702.h"
#include "reflected/CCharClassAttackComponent/CTunableCharClassAttackComponent.h"
#include "types.h"

using base::global::CStrId;

struct UnkCannonAI_l3fc8f4 {
    u8 pad_0x0[0x146cc];
    u32 area;  // 0x146cc
    bool no_damage;  // 0x146d0
};

struct UnkCannonDamageRequest_l3fc8f4 {
    u8 pad_0x0[0xb8];
    CStrId id;  // 0xb8
};

void CCentralUnitCannonAIComponent_SetCannonBeamDamage(UnkCannonAI_l3fc8f4* self, void* arg, UnkCannonDamageRequest_l3fc8f4* request) {
    fn_7101105c90(reinterpret_cast<UnkKraidAI2*>(self), arg, reinterpret_cast<UnkKraidRequest*>(request));
    const auto* tunable = reinterpret_cast<const CCharClassAttackComponent::CTunableCharClassAttackComponent*>(
        &g_tunable_char_class_attack_component);
    UnkRequest* damage = reinterpret_cast<UnkRequest*>(request);
    switch (self->area) {
    case 0: {
        static CStrId s_id("fDamageCentralUnitCannonBeamCaves", true);
        request->id = s_id;
        fn_71008c1538(damage, tunable->fDamageCentralUnitCannonBeamCaves);
        break;
    }
    case 1: {
        static CStrId s_id("fDamageCentralUnitCannonBeamMagma", true);
        request->id = s_id;
        fn_71008c1538(damage, tunable->fDamageCentralUnitCannonBeamMagma);
        break;
    }
    case 2: {
        static CStrId s_id("fDamageCentralUnitCannonBeamLab", true);
        request->id = s_id;
        fn_71008c1538(damage, tunable->fDamageCentralUnitCannonBeamLab);
        break;
    }
    case 3: {
        static CStrId s_id("fDamageCentralUnitCannonBeamForest", true);
        request->id = s_id;
        fn_71008c1538(damage, tunable->fDamageCentralUnitCannonBeamForest);
        break;
    }
    case 4: {
        static CStrId s_id("fDamageCentralUnitCannonBeamSanc", true);
        request->id = s_id;
        fn_71008c1538(damage, tunable->fDamageCentralUnitCannonBeamSanc);
        break;
    }
    }
    if (self->no_damage)
        fn_71008c1538(damage, 0.0f);
}

#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>
#include "base/UnkCloneRecords.h"
#include "base/UnkNamedRegistry.h"
#include "base/UnkTimedCurve.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBlackboard.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkMinimapRect.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTUProperty.h"
#include "game/UnkTypedValue.h"
#include "game/UnkXformNode.h"
#include "types.h"

// The owner as the camera follow and the properties see it.
struct UnkMmOwner_b0199 {
    u8 unk_0x0[0x9c];
    f32 margin;  // 0x9c
    u8 unk_0xa0[0x70];
    base::global::CStrId field_0x110;
    u8 unk_0x118[0xd63d30 - 0x118];
    UnkMinimapRect view;  // 0xd63d30
    u8 unk_0xd63d40[0x10];
    f32 offset[2];        // 0xd63d50
    u8 unk_0xd63d58[0x14];
    f32 cam[9];           // 0xd63d6c
};

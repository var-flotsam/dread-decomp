#pragma once

// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkDefaultAllocator.h"
#include "base/UnkVtableList.h"
#include "base/file/CPackManagerDevice.h"
#include "base/file/UnkFileDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/StringPoolInternals.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/CSoundSystem.h"
#include "game/CBlackboard.h"
#include "game/CBossAIComponent.h"
#include "game/CGameManager/CTunableGameManager.h"
#include "game/UnkGameBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkIdTextData.h"
#include "game/UnkNamedObject.h"
#include "game/UnkNamedUser.h"
#include "game/UnkPtrList.h"
#include "game/UnkPtrListNode.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2727.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU2768.h"
#include "game/UnkTU341.h"
#include "game/UnkTU500.h"
#include "game/UnkTU57.h"
#include "game/UnkTU63.h"
#include "game/UnkTU83.h"
#include "game/UnkTUProperty.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

// Callbacks run before the blackboard pass.
struct UnkStepCallback {
    // Union members: no type-based alias info, so the array's count is reloaded after each copy.
    union {
        void* context;
    };
    union {
        void (*fn)(void* context);
    };
    UnkStepCallback() = default;
    UnkStepCallback(const UnkStepCallback& other) : context(other.context), fn(other.fn) {}
};

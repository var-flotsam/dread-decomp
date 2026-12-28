#pragma once

// CTunableGameManager: functions and globals of this translation unit that other files use (tools/tu_map.py unit 2554,
// 0x7100e04d68-0x7100e06ce0). One declaration per symbol: include this instead of declaring one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkCopiedVector.h"
#include "game/UnkWordsValue.h"
#include "base/global/CStrId.h"
#include "game/UnkSpawnDefRef_b52.h"
#include "types.h"

struct UnkActorDefFactory;
struct UnkTunable;
extern UnkTunable g_tunable_music_volume;  // The music volume tunable.
extern char g_unk_7101aa9ac0[];  // The list's base vtable.
extern char g_unk_7101aa9aa0[];  // The object's vtable.
extern void* g_unk_7101aa9ae0[];
UnkCopiedVector<UnkWordsValue>* fn_7100e05764(UnkCopiedVector<UnkWordsValue>* self, const UnkCopiedVector<UnkWordsValue>* other);
UnkSpawnDefRef_b52 fn_7100e051b4(UnkActorDefFactory* factory, const base::global::CStrId* name);

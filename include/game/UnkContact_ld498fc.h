#pragma once

// Unit 2506's contact: what UnkTU2506_TestPair_ld498fc.cpp lists and fn_7100d4a138 turns round.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/UnkNoArg.h"
#include "game/CTakumakuAIComponent.h"
#include "game/UnkTU2506.h"
#include "game/CAbilityShinespark.h"
#include "game_s2/UnkRefObject.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

// A counted reference held by a contact.
struct UnkContactRef_ld498fc {
    UnkRefObject* object;

    ~UnkContactRef_ld498fc() {
        if (UnkRefObject* o = object) {
            if (--o->ref_count == 0)
                o->vf_0x10();
        }
    }
};

// Where two shapes touch: a target record (UnkTarget_l9f0c34) that lets go of its references.
#pragma pack(push, 4)
struct UnkContact_ld498fc {
    UnkContactRef_ld498fc refs[2];
    u32 words[13];  // 0x10
    u32 unk_0x44;

    UnkContact_ld498fc(const UnkContact_ld498fc& other) { fn_7100331c7c(this, &other); }
    UnkContact_ld498fc(UnkWeakTarget* first, const UnkTakumakuSettings* settings, UnkWeakTarget* second) {
        fn_71006d4d4c(reinterpret_cast<UnkTakumakuRequest*>(this), first, settings, second);
    }
};
#pragma pack(pop)
static_assert(sizeof(UnkContact_ld498fc) == 0x48, "UnkContact_ld498fc layout");

// The same contact as the other shape sees it. The first argument is not passed.
struct UnkHit_ld4a138;
UnkContact_ld498fc fn_7100d4a138(UnkNoArg self, const UnkHit_ld4a138* contact);

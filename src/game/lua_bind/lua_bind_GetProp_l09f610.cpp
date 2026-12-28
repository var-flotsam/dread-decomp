// lua_bind's unit (unit 2674), fn_710109f610: a script binding that reads the property named by the
// second argument in the section named by the first, from the game manager's blackboard at +0x820,
// and returns it to the script as a bool, number, integer or string (nothing when it is missing).
// A twin of fn_71010a0190, which reads the blackboard at +0xeb8.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManager.h"
#include "game/UnkStrIdHandle.h"
#include "game/UnkTU2677.h"
#include "game/UnkTU500.h"
#include "types.h"

#include "../../game_aca57c/UnkBufferString.h"

using base::global::CStrId;

int fn_710109f610(lua_State* L) {
    UnkGameManager* manager = g_unk_7101d47310;
    const char* section;
    const char* name;
    if (fn_71010c0270(L, "ss", &section, &name)) {
        CBlackboard* blackboard = &manager->field_0x820;
        CStrId sectionId(section, true);
        CStrId nameId(name, true);
        UnkStrIdHandle handle(nameId);
        if (fn_71010474f4(blackboard, sectionId, handle.id)) {
            s32 type = fn_71010475d0(blackboard, sectionId, handle.id);
            if (type == 'b') {
                bool value = false;
                if (CBlackboard::CSection* found = fn_7101047270(blackboard, sectionId))
                    fn_710006d11c(found, &handle.id, &value);
                return fn_71010c0b40(L, "b", value);
            } else if (type == 'f') {
                f32 value = 0.0f;
                if (CBlackboard::CSection* found = fn_7101047270(blackboard, sectionId))
                    fn_7100395b34(found, &handle.id, &value);
                return fn_71010c0b40(L, "f", value);
            } else if (type == 'i') {
                s32 value = 0;
                if (CBlackboard::CSection* found = fn_7101047270(blackboard, sectionId))
                    fn_7100395a30(found, &handle.id, &value);
                return fn_71010c0b40(L, "i", value);
            } else if (type == 's') {
                UnkBufferString<0x100, g_inline_string_256_allocator_vtable> value(g_empty_text);
                if (CBlackboard::CSection* found = fn_7101047270(blackboard, sectionId))
                    fn_7100395c38(found, &handle.id, value.Str());
                const char* text = value.Str()->data;
                return fn_71010c0b40(L, "s", text ? text : g_empty_text);
            }
        }
    }
    return 0;
}

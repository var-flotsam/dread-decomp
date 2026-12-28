// Unit 101 of tools/tu_map.py (no reflected class): drops a module-local count of live voices by one
// (called by src/base/snd/UnkSoundVoiceList_b56.cpp when a voice stops; fn_710010519c raises it).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkTU101.h"
#include "types.h"

void fn_7100104ef4() { g_unk_7108b6c470--; }

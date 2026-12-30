#pragma once

#ifdef __cplusplus
extern "C" {
#endif

bool SwitchModMenu_IsOpen(void);
bool SwitchModMenu_GetUnlockAll(void);
int SwitchModMenu_GetButtonLayout(void); // 0 XBOX, 1 NINTENDO, 2 GAMECUBE
bool SwitchModMenu_GetHdTextures(void);
bool SwitchModMenu_HasHdTextures(void);
bool SwitchModMenu_GetHdMipmaps(void);
int SwitchModMenu_GetAnisoLevel(void);
int SwitchModMenu_GetMsaaLevel(void);
int SwitchModMenu_GetMsaaLevelUi(void);
bool SwitchModMenu_GetFillScreen(void);
int SwitchModMenu_GetPictureShape(void);
bool SwitchModMenu_GetOpeningMovie(void);
bool SwitchModMenu_ReadOpeningMovie(void);
int SwitchModMenu_GetCursor(void);
bool SwitchModMenu_WasApplied(void);
void SwitchModMenu_ResetPauseState(void);
bool SwitchModMenu_TickPause(void);
void SwitchModMenu_WaitReleaseOnExit(void);

#ifdef __cplusplus
}
#endif

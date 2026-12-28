#ifndef ENGINE_LIBS_H
#define ENGINE_LIBS_H

/* The library functions the game's code calls, with the SDK or runtime functions they are where
 * known. */

#include "engine/data.h"
#include "types.h"

extern s32 data_0212acc8;
extern s32 data_0212ad04;
extern s32 data_0212af20;
extern s32 (*data_0213e488)();
extern s32 data_0213e490;
extern u8 data_0212ad34[];

/* NitroSystem's expanded heap (NNS_FndExpHeap), which the game's two heaps are */
struct NNSiFndHeapHead;
/* NNS_FndCreateExpHeapEx(void *start, u32 size, u16 flags), its parameters
 * left open while its caller holds the arena block as a u32 */
struct NNSiFndHeapHead *NNS_FndCreateExpHeapEx();
/* NNS_FndAllocFromExpHeapEx: a negative alignment takes the block from the
 * heap's end */
void *NNS_FndAllocFromExpHeapEx(struct NNSiFndHeapHead *heap, u32 size, s32 alignment);
/* NNS_FndFreeToExpHeap(heap, void *block), its parameters left open while
 * some callers hold their blocks as an s32 */
void NNS_FndFreeToExpHeap();
/* NNS_FndGetTotalFreeSizeForExpHeap */
u32 NNS_FndGetTotalFreeSizeForExpHeap(struct NNSiFndHeapHead *heap);

s32 RunListNodeCallbacks();
void func_0202ed30(void);
void *NNS_G2dGetAnimSequenceByIdx(void *file, s32 index);
s32 NNS_G2dGetUnpackedAnimBank();
s32 NNS_G2dGetUnpackedCellBank();
void NNS_G2dTickCellAnimation(void *anim, u16 frame);
void NNS_G2dSetCellAnimationSequence(void *anim, void *entry);
s32 NNS_G2dInitCellAnimation();
s32 NNS_G2dGetUnpackedCharacterData();
s32 NNS_G2dGetUnpackedPaletteCompressInfo();
s32 NNS_G2dGetUnpackedPaletteData();
s32 NNS_SndMain();
s32 NNS_SndInit();
s32 NNS_SndArcInit();
s32 NNS_SndHeapLoadState();
s32 NNS_SndHeapSaveState();
s32 NNS_SndHeapCreate();
s32 NNS_SndArcLoadBank();
s32 NNS_SndArcLoadSeqArc();
s32 NNS_SndArcPlayerSetup();
s32 func_020c0020();
/* The actor VRAM managers of main, in ARM9 gap 11: reserve blocks from a
 * screen's actor pool and drop what was in use past a point. */
s32 func_020c1fe0(s32 blocks);
s32 func_020c2034(s32 blocks);
void func_020c1fc8(s32 used);
void func_020c201c(s32 used);
s32 FS_ReadFileAsync();
s32 FS_OpenFile();
s32 FS_InitFile();
s32 NNS_G2dGetUnpackedScreenData();
void FS_CloseFile();
s32 FS_ReadFile();
u32 FS_TryLoadTable(void *dst, u32 size);
s32 GX_VBlankIntr(s32 enable);
s32 GX_DisableBankForLCDC();
s32 GX_ResetBankForSubOBJExtPltt();
s32 GX_ResetBankForSubBGExtPltt();
s32 GX_ResetBankForSubOBJ();
s32 GX_ResetBankForSubBG();
s32 GX_ResetBankForClearImage();
s32 GX_ResetBankForTexPltt();
s32 GX_ResetBankForTex();
s32 GX_ResetBankForOBJExtPltt();
s32 GX_ResetBankForBGExtPltt();
s32 GX_ResetBankForOBJ();
s32 GX_ResetBankForBG();
s32 GX_SetBankForLCDC();
s32 G2x_SetBlendAlpha_();
s32 GXS_LoadBG3Scr();
s32 GX_LoadBG3Scr();
s32 GXS_LoadBG2Scr();
s32 GX_LoadBG2Scr();
s32 GXS_LoadBG1Scr();
s32 GX_LoadBG1Scr();
s32 GXS_LoadBG0Scr();
s32 GX_LoadBG0Scr();
s32 MATH_CountPopulation();
s32 MIi_CpuClear16();
void MIi_CpuClear32(s32 value, void *dst, u32 size);
void MI_UncompressLZ16();
void MI_UncompressHuffman();
void MI_UncompressRL16();
s32 OS_EnableIrqMask(s32 mask);
s32 MIi_CpuClearFast();
s32 MI_CpuFill8();
s32 MI_CpuCopy8();
s32 OS_GetLockID();
s32 OS_ReleaseLockID();
s32 DC_FlushRange();
s32 OS_EnableInterrupts(void);
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32 state);
s32 OS_ResetSystem();
s32 OS_Terminate();
s32 WM_GetLinkLevel();
s32 CARD_UnlockBackup();
s32 CARD_GetResultCode();
s32 CARD_TryWaitBackupAsync();
s32 CARD_GetBackupSectorSize();
s32 DWC_GetAIDBitmap();
s32 DWC_CloseConnectionHard();
s32 DWC_SendReliableBitmap();
s32 DWC_GetLinkLevel();
s32 DWC_CreateExchangeToken();
s32 DWC_CreateFriendKeyToken();
s64 DWC_CreateFriendKey();
s32 DWC_ClearDirtyFlag();
s32 DWC_CheckDirtyFlag();
s32 DWC_CheckValidConsole();
s32 DWC_CheckUserData();
s32 DWC_CreateUserData();
s32 DWC_CheckFriendKey();
s32 NNS_SndHandleInit();
s32 DWC_SetConnectionClosedCallback();
s32 DWC_UpdateServersAsync();
s32 DWC_SetUserRecvCallback();
s32 DWC_SetUserSendCallback();
s32 DWC_SetMemFunc();
s32 OS_AllocFromArenaLo();
s32 OS_GetArenaLo();
s32 OS_GetArenaHi();
void FX_GetSqrtResult(vu16 *reg, s32 brightness);
void GXS_SetGraphicsMode(s32 mode);
void GX_SetGraphicsMode(s32 mode, s32 flags, s32 value);
void GX_SetBankForSubOBJExtPltt(s32 value);
void GX_SetBankForSubBGExtPltt(s32 value);
void GX_SetBankForSubOBJ(s32 value);
void GX_SetBankForSubBG(s32 value);
void GX_SetBankForOBJExtPltt(s32 value);
void GX_SetBankForBGExtPltt(s32 value);
void GX_SetBankForOBJ(s32 value);
void GX_SetBankForBG(s32 value);
s16 WM_GetNextTgid();
s32 _s32_div_f();
u64 _ll_udiv(u64 value, u64 divisor); /* the 64-bit unsigned divide helper */
float _fmul(float a, float b);
float func_0202d600(float x);
s32 TP_GetCalibratedPoint();
s32 TP_WaitRawResult();
s32 TP_RequestSamplingAsync();
s32 TP_SetCalibrateParam();
s32 TP_GetUserInfo();
s32 TP_Init();
void *loadFile();
void MIi_CpuCopy16();
void MIi_CpuCopy32();
s32 DWC_IsEqualFriendData();
s32 DWC_IsValidFriendData();
s32 G2S_GetBG3CharPtr();
s32 G2_GetBG3CharPtr();
s32 G2S_GetBG2CharPtr();
s32 G2_GetBG2CharPtr();
s32 G2S_GetBG1CharPtr();
s32 G2_GetBG1CharPtr();
s32 G2S_GetBG3ScrPtr();
s32 G2_GetBG3ScrPtr();
s32 G2S_GetBG2ScrPtr();
s32 G2_GetBG2ScrPtr();
s32 G2S_GetBG1ScrPtr();
s32 G2_GetBG1ScrPtr();
s32 G2_GetBG0ScrPtr();
s32 G2S_GetBG0ScrPtr();
s32 G2S_GetBG0CharPtr();
s32 OS_SPrintf();
void CARD_LockBackup();
s32 CARD_GetCurrentBackupType();
void CARDi_RequestStreamCommand();
void DWC_DeleteBuddyFriendData();

/* The SDK's wireless library (0x020b6bd8-0x020b8a80) */
/* shuts the local wireless link down */
s32 func_020b6c30();
void func_020b6d70(void);
/* the bitmap of the DS connected */
u16 func_020b7604(void);

/* MSL, the Metrowerks C library. Some internal entries keep their argument
 * meanings unresolved, so only known parameters are named. */
s32 ExitTail();
void exit(s32 status);
void abort(void);
void nan(void);
s32 Abs(s32 value);
void AssertionFailed(s32, s32, s32, s32);
void FileResetBuffer(void *);
void ConvertNewlinesNop();
s32 fwrite();
double LdexpViaFrexp(double value, s32 shift);
void wctomb(s32, s32);
s32 WctombSingleByte(s8 *, s8);
s32 MbtowcSingleByte(s16 *, u8 *, s32);
s32 memcmp(u8 *a, u8 *b, s32 count);
void memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void MemsetBody(void *dst, s32 value, u32 size);
void WriteHookNop();
s32 sprintf(char *buffer, const char *fmt, ...);
s32 snprintf(char *buffer, s32 size, const char *fmt, ...);
s32 vsnprintf();
s32 printf();
s32 FormatPutBuffer(void *, const void *, s32);
s32 FormatPutFwrite(s32, s32, s32);
void srand(s32 seed);
s32 rand(void);
s32 sscanf(const u8 *str, const char *fmt, ...);
s32 vsscanf(const u8 *str, const char *fmt, char *args);
s32 ScanStringSourceOp(void *stream, s32 ch, s32 op);
s32 ScanWithSourceFunc();
s32 func_02034454();
s32 strncmp(u8 *s1, u8 *s2, s32 n);
u8 *strcat(u8 *dst, const u8 *src);
s32 strncpy();
s32 strcpy();
s32 strlen(u8 *str);
void atof(s32);
s32 strtod();
void StrtolBase10(s32);
s32 strtol();
s32 fwide(void *stream, s32 mode);
u16 *wmemchr(u16 *buffer, s32 value, s32 count);
void *wmemcpy(u16 *dst, const u16 *src, s32 count);
void vswprintf();
void swprintf(s32 buffer, s32 size, s32 format, ...);
void *FormatPutWideBuffer(void *stream, const u16 *src, s32 count);
u16 *wcscpy(u16 *dst, u16 *src);
s32 wcslen(u16 *str);
s32 func_02038264();
s32 PowBody();
double fabs(double x);
double frexp();
double ldexp();
double func_0203a234(double y, double x);
void pow(void);
s32 G2_GetBG0CharPtr();
s64 DWC_GetFriendKey();
s32 DWC_GetFriendDataType();
s32 GX_GetBankForSubOBJExtPltt();
s32 GX_GetBankForSubBGExtPltt();
s32 GX_GetBankForOBJExtPltt();
s32 GX_GetBankForBGExtPltt();
void G2x_SetBGyAffine_();
void GXS_EndLoadOBJExtPltt();
void GXS_LoadOBJExtPltt();
void GXS_BeginLoadOBJExtPltt();
void GXS_EndLoadBGExtPltt();
void GXS_LoadBGExtPltt();
void GXS_BeginLoadBGExtPltt();
void GX_EndLoadOBJExtPltt();
void GX_LoadOBJExtPltt();
void GX_BeginLoadOBJExtPltt();
void GX_EndLoadBGExtPltt();
void GX_LoadBGExtPltt();
void GX_BeginLoadBGExtPltt();
void GXS_LoadOBJPltt();
void GX_LoadOBJPltt();
s32 GX_LoadBG0Char();
s32 GX_LoadBG1Char();
s32 GX_LoadBG2Char();
s32 GX_LoadBG3Char();
s32 GXS_LoadBG0Char();
s32 GXS_LoadBG1Char();
s32 GXS_LoadBG2Char();
s32 GXS_LoadBG3Char();
void GXS_LoadBGPltt();
void GX_LoadBGPltt();
s32 FS_LoadOverlay(s32 mount, s32 overlay);
s32 FS_UnloadOverlay(s32 mount, s32 overlay);
s32 NNS_SndPlayerPauseAll();
s32 NNS_SndPlayerStopSeq();
s32 NNS_SndArcLoadSeq();
s32 NNS_SndArcPlayerStartSeq();
s32 NNS_SndArcPlayerStartSeqArc();

#endif /* ENGINE_LIBS_H */

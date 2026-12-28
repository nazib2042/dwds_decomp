#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
extern u8 isExchangeEnded[];
extern u8 startWifiExchange[];
extern u8 startTrainingExchange[];
extern u8 isProgram104Ended[];
extern u8 startProgram104[];
extern u8 isFriendCodeMenuEnded[];
extern u8 startFriendCodeMenu[];
extern u8 isFriendRosterMenuEnded[];
extern u8 startFriendRosterMenu[];
extern u8 startWifiConnect[];
extern u8 cmdClearEventChainAtFlag59[];
extern u8 cmdSetEventFlagAndRecord[];
extern u8 cmdResetGame[];
extern u8 cmdRunScreenProgram[];
extern u8 cmdWakeParent[];
extern u8 cmdSuspend[];
extern u8 cmdJumpUnlessTouchedIn[];
extern u8 cmdJumpUnlessPartyHasSpecies[];
extern u8 cmdJumpUnlessStageCount[];
extern u8 cmdStoreFirstSetEventFlag[];
extern u8 cmdAddNameEntryDigimonUnk70[];
extern u8 cmdAddSpeciesCountAndSetFlag[];
extern u8 cmdJumpUnlessButtonOrTappedSprite[];
extern u8 cmdFadeMainScreenOut[];
extern u8 cmdFadeSubScreenOut[];
extern u8 cmdFadeMainScreenIn[];
extern u8 cmdFadeSubScreenIn[];
extern u8 cmdScrollSubBg[];
extern u8 cmdScrollMainBg[];
extern u8 cmdSetSubBgScroll[];
extern u8 cmdSetMainBgScroll[];
extern u8 cmdFadeSubScreenSlotOut[];
extern u8 cmdFadeMainScreenSlotOut[];
extern u8 cmdFadeSubScreenSlotIn[];
extern u8 cmdFadeMainScreenSlotIn[];
extern u8 cmdLoadSubScreenBgLayer[];
extern u8 cmdLoadMainScreenBgLayer[];
extern u8 cmdStartNameEntryFlow[];
extern u8 cmdEnterDigimonName[];
extern u8 cmdOpenNameEntryKind4[];
extern u8 cmdEnterFarmGroupName[];
extern u8 cmdEnterPlayerName[];
extern u8 cmdJumpUnlessSoftReset[];
extern u8 cmdAdvanceDayAndResetFarm[];
extern u8 cmdRunFadeScreenProgram[];
extern u8 cmdStopSubPaletteFlash[];
extern u8 cmdStopMainPaletteFlash[];
extern u8 cmdStartSubPaletteFlash[];
extern u8 cmdStartMainPaletteFlash[];
extern u8 cmdCreateSubScreenWindow[];
extern u8 cmdCreateMainScreenWindow[];
extern u8 cmdSlideOutSubScreenWindow[];
extern u8 cmdSlideOutMainScreenWindow[];
extern u8 cmdSlideInSubScreenWindow[];
extern u8 cmdSlideInMainScreenWindow[];
extern u8 cmdPrintSubMessageConditional[];
extern u8 cmdPrintMainMessageConditional[];
extern u8 cmdPrintSubMessageText[];
extern u8 cmdPrintMainMessageText[];
extern u8 cmdShowFarmResults[];
extern u8 cmdResetSubMapHitTracker[];
extern u8 cmdResetMainMapHitTracker[];
extern u8 cmdOpenListMenu[];
extern u8 cmdCloseMessageWindow[];
extern u8 cmdAskTwoAnswerQuestion[];
extern u8 cmdGetDigimonPlace[];
extern u8 cmdAddMoney[];
extern u8 cmdAdvanceSaveRank[];
extern u8 cmdAddSaveUnk3E38[];
extern u8 cmdJumpUnlessQuestConditionMet[];
extern u8 cmdOpenChoiceMenu[];
extern u8 cmdCloseChoiceMenu[];
extern u8 cmdStartChoiceMenu[];
extern u8 cmdJumpIfOperandsEqual[];
extern u8 cmdJumpIfGameFlagState[];
extern u8 cmdJumpUnlessSaveRankAtLeast[];
extern u8 cmdUnfreezeSubActors[];
extern u8 cmdUnfreezeMainActors[];
extern u8 cmdBeginSubScreenEvent[];
extern u8 cmdBeginMainScreenEvent[];
extern u8 cmdOpenShop[];
extern u8 cmdSetShopMode[];
extern u8 cmdReloadField[];
extern u8 cmdShowSubDigimonMessage[];
extern u8 cmdShowMainDigimonMessage[];
extern u8 cmdGetDigimonUnk1D[];
extern u8 cmdGetSubActorPosition[];
extern u8 cmdGetMainActorPosition[];
extern u8 cmdRestoreBgm[];
extern u8 cmdSaveBgm[];
extern u8 cmdHealParty[];
extern u8 cmdSetBattleParameters[];
extern u8 cmdSetBattleMusic[];
extern u8 cmdSetBattleBackground[];
extern u8 cmdSetBattleFlags[];
extern u8 cmdJumpUnlessGlobal22One[];
extern u8 cmdJumpUnlessGlobal22Zero[];
extern u8 cmdSetGlobal9And27To4[];
extern u8 cmdStartBattle[];
extern u8 cmdSetGlobal9And27To1[];
extern u8 cmdNoopFC[];
extern u8 cmdStartTradeExchange[];
extern u8 cmdStartLinkBattle[];
extern u8 cmdSetGlobal9And27To13[];
extern u8 cmdSetGlobal9And27To3[];
extern u8 cmdReturnToField[];
extern u8 cmdStartSubActorPaletteFlashChecked[];
extern u8 cmdStartMainActorPaletteFlash[];
extern u8 cmdStopSubActorPaletteFlashChecked[];
extern u8 cmdStopMainActorPaletteFlash[];
extern u8 cmdStartSubActorPaletteFlashFixed[];
extern u8 cmdStartMainActorPaletteFlashFixed[];
extern u8 cmdCreateFarm[];
extern u8 cmdSetFarmScreenSpriteAnim[];
extern u8 cmdNoopD9[];
extern u8 cmdNoopD8[];
extern u8 cmdCloseFarmScreen[];
extern u8 cmdOpenFarmScreen[];
extern u8 cmdChooseFromTextPair[];
extern u8 cmdChooseFromDigimonText[];
extern u8 cmdReleaseThreadSprites[];
extern u8 cmdWaitForMainSpriteGone[];
extern u8 cmdSetThreadSpriteAnim[];
extern u8 cmdStartSpriteCurveMove[];
extern u8 cmdFreeThreadSprites[];
extern u8 cmdMoveThreadSprites[];
extern u8 cmdSetThreadSpritePos[];
extern u8 cmdCreateThreadSubSprite[];
extern u8 cmdCreateThreadMainSprite[];
extern u8 cmdJumpUnlessAnyFlagsMatch[];
extern u8 cmdJumpIfAnyFlagDiffers[];
extern u8 cmdResumeSubPaletteEffects[];
extern u8 cmdResumeMainPaletteEffects[];
extern u8 cmdPauseSubPaletteEffects[];
extern u8 cmdPauseMainPaletteEffects[];
extern u8 cmdWakeChildThread[];
extern u8 cmdSuspendChildThread[];
extern u8 cmdWaitForEventFlag[];
extern u8 cmdWaitForButtons[];
extern u8 cmdJumpIfGoodsFull[];
extern u8 cmdSubtractChildVar[];
extern u8 cmdAddChildVar[];
extern u8 cmdCopyChildVar[];
extern u8 cmdSetChildVar[];
extern u8 cmdShowSubDigimonStageMessage[];
extern u8 cmdShowMainDigimonStageMessage[];
extern u8 cmdShowSubDigimonExtraMessage[];
extern u8 cmdShowMainDigimonExtraMessage[];
extern u8 cmdShowSubDigimonBankMessage[];
extern u8 cmdShowMainDigimonBankMessage[];
extern u8 cmdShowSubDigimonDialogue[];
extern u8 cmdShowMainDigimonDialogue[];
extern u8 cmdCloseSubMessage[];
extern u8 cmdCloseMainMessage[];
extern u8 cmdShowSubMessage[];
extern u8 cmdShowMainMessage[];
extern u8 cmdWaitForSubScreenPaletteFade[];
extern u8 cmdWaitForMainScreenPaletteFade[];
extern u8 cmdShiftSubScreenPaletteDown[];
extern u8 cmdShiftMainScreenPaletteDown[];
extern u8 cmdShiftSubScreenPaletteUp[];
extern u8 cmdShiftMainScreenPaletteUp[];
extern u8 cmdFadeSubScreenPaletteToColorOut[];
extern u8 cmdFadeMainScreenPaletteToColorOut[];
extern u8 cmdFadeSubPaletteOutPaced[];
extern u8 cmdFadeMainPaletteOutPaced[];
extern u8 cmdFadeSubScreenPalettesOut[];
extern u8 cmdFadeMainScreenPalettesOut[];
extern u8 cmdFadeSubPaletteInPaced[];
extern u8 cmdFadeMainPaletteInPaced[];
extern u8 cmdFadeSubScreenPalettesIn[];
extern u8 cmdFadeMainScreenPalettesIn[];
extern u8 cmdWaitForScriptThreadUsed[];
extern u8 cmdWaitForChildSlot[];
extern u8 cmdStartChildThreadWithSprites[];
extern u8 cmdStartChildThread[];
extern u8 cmdStartThreadFromOperand[];
extern u8 cmdStartThread[];
extern u8 cmdStartSubActorTimedSprite[];
extern u8 cmdStartMainActorTimedSprite[];
extern u8 cmdOpenMarkerTextBoxWithMode[];
extern u8 cmdOpenMarkerTextBox[];
extern u8 cmdRandomToVar[];
extern u8 cmdJumpIfGlobalEqualsAndWait[];
extern u8 cmdJumpUnlessGlobalOrValueSet[];
extern u8 cmdJumpUnlessGlobalSharesBit[];
extern u8 cmdJumpUnlessGlobalCompares[];
extern u8 cmdSubtractFromGlobal[];
extern u8 cmdAddToGlobal[];
extern u8 cmdWaitForGlobal[];
extern u8 cmdSetGlobal[];
extern u8 cmdCopyGlobalToVar[];
extern u8 cmdCopyVarToGlobal[];
extern u8 cmdJumpUnlessItemState[];
extern u8 cmdJumpUnlessCanAddItem[];
extern u8 cmdRemoveItemAndSetName[];
extern u8 cmdSaveGame[];
extern u8 cmdClearInput[];
extern u8 cmdStoreProgressValue[];
extern u8 cmdUpdateQuestEventFlags[];
extern u8 cmdGiveFarmItem[];
extern u8 cmdGiveItem[];
extern u8 cmdAddDigimonToParty[];
extern u8 cmdSetSubMapStateValue[];
extern u8 cmdSetMainMapStateValue[];
extern u8 cmdSetSubActorUnk82[];
extern u8 cmdSetMainActorUnk82[];
extern u8 cmdSetSubActorOamPriority[];
extern u8 cmdSetMainActorOamPriority[];
extern u8 cmdSetSubActorPriority[];
extern u8 cmdSetMainActorPriority[];
extern u8 cmdSetSubMapColor[];
extern u8 cmdSetMainMapColor[];
extern u8 cmdHideSubActorExtra[];
extern u8 cmdHideMainActorExtra[];
extern u8 cmdShowSubActorExtra[];
extern u8 cmdShowMainActorExtra[];
extern u8 cmdEnableSubActorFlag20000[];
extern u8 cmdEnableMainActorFlag20000[];
extern u8 cmdClearSubActorFlag20000[];
extern u8 cmdClearMainActorFlag20000[];
extern u8 cmdHideSubActor[];
extern u8 cmdHideMainActor[];
extern u8 cmdShowSubActor[];
extern u8 cmdShowMainActor[];
extern u8 cmdFreezeSubActor[];
extern u8 cmdFreezeMainActor[];
extern u8 cmdUnfreezeSubActor[];
extern u8 cmdUnfreezeMainActor[];
extern u8 cmdSetSubActorCell[];
extern u8 cmdSetMainActorCell[];
extern u8 cmdPauseSubActorAnimation[];
extern u8 cmdPauseMainActorAnimation[];
extern u8 cmdResumeSubActorAnimation[];
extern u8 cmdResumeMainActorAnimation[];
extern u8 cmdSetSubActorAnimation[];
extern u8 cmdSetMainActorAnimation[];
extern u8 cmdFixSubActorFacing[];
extern u8 cmdFixMainActorFacing[];
extern u8 cmdFreeSubActorFacing[];
extern u8 cmdFreeMainActorFacing[];
extern u8 cmdAddSubRouteCell[];
extern u8 cmdAddMainRouteCell[];
extern u8 cmdAddSubRoutePauseAnimation[];
extern u8 cmdAddMainRoutePauseAnimation[];
extern u8 cmdAddSubRouteResumeAnimation[];
extern u8 cmdAddMainRouteResumeAnimation[];
extern u8 cmdAddSubRouteAnimation[];
extern u8 cmdAddMainRouteAnimation[];
extern u8 cmdAddSubRouteFixFacing[];
extern u8 cmdAddMainRouteFixFacing[];
extern u8 cmdAddSubRouteFreeFacing[];
extern u8 cmdAddMainRouteFreeFacing[];
extern u8 cmdAddSubRouteFace[];
extern u8 cmdAddMainRouteFace[];
extern u8 cmdAddSubRouteWait[];
extern u8 cmdAddMainRouteWait[];
extern u8 cmdAddSubRouteWaitArrival[];
extern u8 cmdAddMainRouteWaitArrival[];
extern u8 cmdAddSubRouteWalkBy[];
extern u8 cmdAddMainRouteWalkBy[];
extern u8 cmdAddSubRouteWalkTo[];
extern u8 cmdAddMainRouteWalkTo[];
extern u8 cmdEndSubRoute[];
extern u8 cmdEndMainRoute[];
extern u8 cmdWaitForSubActorRoute[];
extern u8 cmdWaitForMainActorRoute[];
extern u8 cmdStopSubActorRoute[];
extern u8 cmdStopMainActorRoute[];
extern u8 cmdStartSubActorRoute[];
extern u8 cmdStartMainActorRoute[];
extern u8 cmdWaitForSubMapScroll[];
extern u8 cmdWaitForMainMapScroll[];
extern u8 cmdScrollSubMapBy[];
extern u8 cmdScrollMainMapBy[];
extern u8 cmdScrollSubMapTo[];
extern u8 cmdScrollMainMapTo[];
extern u8 cmdClearSubActorScroll[];
extern u8 cmdClearMainActorScroll[];
extern u8 cmdScrollSubMapToActor[];
extern u8 cmdScrollMainMapToActor[];
extern u8 cmdWaitForSubActorWalk[];
extern u8 cmdWaitForMainActorWalk[];
extern u8 cmdWalkSubActorToActorOffset[];
extern u8 cmdWalkMainActorToActorOffset[];
extern u8 cmdWalkSubActorToRectY[];
extern u8 cmdWalkMainActorToRectY[];
extern u8 cmdWalkSubActorToRectX[];
extern u8 cmdWalkMainActorAcrossToRect[];
extern u8 cmdWalkSubActorToRectCenter[];
extern u8 cmdWalkMainActorToRectCenter[];
extern u8 cmdWalkSubActorToActor[];
extern u8 cmdWalkMainActorToActor[];
extern u8 cmdWalkSubActorBy[];
extern u8 cmdWalkMainActorBy[];
extern u8 cmdWalkSubActorToPoint[];
extern u8 cmdWalkMainActorToPoint[];
extern u8 cmdStandSubActor[];
extern u8 cmdStandMainActor[];
extern u8 cmdResumeSubActorWander[];
extern u8 cmdResumeMainActorWander[];
extern u8 cmdPauseSubActorWander[];
extern u8 cmdPauseMainActorWander[];
extern u8 cmdStartSubActorWander[];
extern u8 cmdStartMainActorWander[];
extern u8 cmdJumpEventScriptAndRemember[];
extern u8 cmdJumpEventScript[];
extern u8 cmdStopSubMap[];
extern u8 cmdStopMainMap[];
extern u8 cmdAlignPartySubActors[];
extern u8 cmdAlignPartyMainActors[];
extern u8 cmdCreatePartySubActors[];
extern u8 cmdCreatePartyMainActors[];
extern u8 cmdCreateSubActorAt[];
extern u8 cmdCreateMainActorAt[];
extern u8 cmdClearSubMapFlag954[];
extern u8 cmdClearMainMapFlag950[];
extern u8 cmdSetSubMapFlag954[];
extern u8 cmdSetMainMapFlag950[];
extern u8 cmdEndSubActor[];
extern u8 cmdEndMainActor[];
extern u8 cmdCreateSubActor[];
extern u8 cmdCreateMainActor[];
extern u8 cmdCreateSubActorInFreeSlot[];
extern u8 cmdCreateMainActorInFreeSlot[];
extern u8 cmdSetSubMapRect[];
extern u8 cmdSetMainMapRect[];
extern u8 cmdStartSubActorTask[];
extern u8 cmdStartMainActorTask[];
extern u8 cmdStartSubMapSpriteTask[];
extern u8 cmdStartMainMapSpriteTask[];
extern u8 cmdStartSubMap[];
extern u8 cmdStartMainMap[];
extern u8 cmdStartSubMapScrolling[];
extern u8 cmdStartMainMapScrolling[];
extern u8 cmdClearMapEventFlags[];
extern u8 cmdRunSaveTaskWithResult[];
extern u8 cmdSaveThenRestoreSubMap[];
extern u8 cmdCloseMessagesAndFadeIn[];
extern u8 cmdStopSubMapTask[];
extern u8 cmdStopMainMapTask[];
extern u8 cmdLoadSubMap[];
extern u8 cmdLoadMainMap[];
extern u8 cmdCallOv003Handler[];
extern u8 cmdFinishChildThreadAfterCurve[];
extern u8 cmdEndThread[];
extern u8 cmdJumpUnlessButtons[];
extern u8 cmdJumpUnlessVarCompares[];
extern u8 cmdSetVar[];
extern u8 cmdDecrementVar[];
extern u8 cmdSubtractVar[];
extern u8 cmdNegateVar[];
extern u8 cmdAddToVar[];
extern u8 cmdIncrementVar[];
extern u8 cmdPlaySound[];
extern u8 cmdPlayBgm[];
extern u8 cmdJumpUnlessLocalFlag[];
extern u8 cmdJumpUnlessFlagIs[];
extern u8 cmdClearLocalFlag[];
extern u8 cmdSetLocalFlag[];
extern u8 cmdClearFlag[];
extern u8 cmdSetFlag[];
extern u8 cmdRandomRangeToVar[];
extern u8 cmdRandom[];
extern u8 cmdSleep[];
extern u8 cmdGotoInThread[];
extern u8 cmdGoto[];
extern u8 cmdReturn[];
extern u8 cmdCall[];
extern u8 cmdJumpAhead[];
extern u8 cmdJumpAndWaitIfFlag[];
extern u8 cmdJumpAheadIfVarEqualsAndWait[];
extern u8 cmdJumpAheadAndWait[];
extern u8 cmdJumpBackAndWait[];
extern u8 isExchangeTaskIdle[];
extern u8 startExchangeTask[];
extern u8 startFarmVisitExchangeTask[];
extern u8 isStaffRollDone[];
extern u8 startStaffRoll[];

u32 data_02136684[4] = {
    (u32) startExchangeTask,
    (u32) startTrainingExchange,
    (u32) startFarmVisitExchangeTask,
    (u32) startStaffRoll,
};
u32 data_02136694[4] = {
    (u32) isExchangeTaskIdle,
    (u32) isExchangeEnded,
    (u32) isExchangeTaskIdle,
    (u32) isStaffRollDone,
};
u32 data_021366a4[5] = {
    (u32) startWifiConnect,  (u32) startFriendRosterMenu, (u32) startFriendCodeMenu,
    (u32) startWifiExchange, (u32) startProgram104,
};
u32 data_021366b8[5] = {
    0x0u, (u32) isFriendRosterMenuEnded, (u32) isFriendCodeMenuEnded, (u32) isExchangeEnded, (u32) isProgram104Ended,
};
u32 SCRIPT_COMMANDS[364] = {
    (u32) cmdJumpBackAndWait,
    (u32) cmdJumpAheadAndWait,
    (u32) cmdCall,
    (u32) cmdReturn,
    (u32) cmdGoto,
    (u32) cmdSleep,
    (u32) cmdJumpUnlessFlagIs,
    (u32) cmdJumpAhead,
    (u32) cmdRandom,
    (u32) cmdSetFlag,
    (u32) cmdClearFlag,
    (u32) cmdSetLocalFlag,
    (u32) cmdClearLocalFlag,
    (u32) cmdJumpUnlessLocalFlag,
    (u32) cmdPlayBgm,
    (u32) cmdPlaySound,
    (u32) cmdIncrementVar,
    (u32) cmdDecrementVar,
    (u32) cmdAddToVar,
    (u32) cmdNegateVar,
    (u32) cmdSubtractVar,
    (u32) cmdSetVar,
    (u32) cmdJumpUnlessVarCompares,
    (u32) cmdJumpUnlessButtons,
    (u32) cmdEndThread,
    (u32) cmdCallOv003Handler,
    (u32) cmdStartMainMap,
    (u32) cmdStartSubMap,
    (u32) cmdLoadMainMap,
    (u32) cmdLoadSubMap,
    (u32) cmdStartMainMapSpriteTask,
    (u32) cmdStartMainActorTask,
    (u32) cmdSetMainMapRect,
    (u32) cmdSetSubMapRect,
    (u32) cmdCreateMainActorInFreeSlot,
    (u32) cmdCreateSubActorInFreeSlot,
    (u32) cmdCreateMainActor,
    (u32) cmdCreateSubActor,
    (u32) cmdSetMainMapFlag950,
    (u32) cmdSetSubMapFlag954,
    (u32) cmdCreateMainActorAt,
    (u32) cmdCreateSubActorAt,
    (u32) cmdCreatePartyMainActors,
    (u32) cmdCreatePartySubActors,
    (u32) cmdCopyVarToGlobal,
    (u32) cmdCopyGlobalToVar,
    (u32) cmdSetGlobal,
    (u32) cmdWaitForGlobal,
    (u32) cmdAddToGlobal,
    (u32) cmdSubtractFromGlobal,
    (u32) cmdJumpUnlessGlobalCompares,
    (u32) cmdJumpUnlessGlobalSharesBit,
    (u32) cmdJumpUnlessGlobalOrValueSet,
    (u32) cmdJumpIfGlobalEqualsAndWait,
    (u32) cmdStopMainMap,
    (u32) cmdStopSubMap,
    (u32) cmdJumpEventScript,
    (u32) cmdJumpEventScriptAndRemember,
    (u32) cmdClearMainMapFlag950,
    (u32) cmdClearSubMapFlag954,
    (u32) cmdStartMainActorWander,
    (u32) cmdStartSubActorWander,
    (u32) cmdPauseMainActorWander,
    (u32) cmdPauseSubActorWander,
    (u32) cmdResumeMainActorWander,
    (u32) cmdResumeSubActorWander,
    (u32) cmdStandMainActor,
    (u32) cmdStandSubActor,
    (u32) cmdWalkMainActorToPoint,
    (u32) cmdWalkSubActorToPoint,
    (u32) cmdWaitForMainActorWalk,
    (u32) cmdWaitForSubActorWalk,
    (u32) cmdScrollMainMapToActor,
    (u32) cmdScrollSubMapToActor,
    (u32) cmdClearMainActorScroll,
    (u32) cmdClearSubActorScroll,
    (u32) cmdStartMainActorRoute,
    (u32) cmdStartSubActorRoute,
    (u32) cmdWaitForMainActorRoute,
    (u32) cmdWaitForSubActorRoute,
    (u32) cmdEndMainRoute,
    (u32) cmdEndSubRoute,
    (u32) cmdAddMainRouteWalkTo,
    (u32) cmdAddSubRouteWalkTo,
    (u32) cmdAddMainRouteWalkBy,
    (u32) cmdAddSubRouteWalkBy,
    (u32) cmdAddMainRouteWaitArrival,
    (u32) cmdAddSubRouteWaitArrival,
    (u32) cmdAddMainRouteWait,
    (u32) cmdAddSubRouteWait,
    (u32) cmdAddMainRouteFace,
    (u32) cmdAddSubRouteFace,
    (u32) cmdAddMainRouteFreeFacing,
    (u32) cmdAddSubRouteFreeFacing,
    (u32) cmdAddMainRouteFixFacing,
    (u32) cmdAddSubRouteFixFacing,
    (u32) cmdAddMainRouteAnimation,
    (u32) cmdAddSubRouteAnimation,
    (u32) cmdAddMainRouteResumeAnimation,
    (u32) cmdAddSubRouteResumeAnimation,
    (u32) cmdAddMainRoutePauseAnimation,
    (u32) cmdAddSubRoutePauseAnimation,
    (u32) cmdAddMainRouteCell,
    (u32) cmdAddSubRouteCell,
    (u32) cmdFreeMainActorFacing,
    (u32) cmdFreeSubActorFacing,
    (u32) cmdFixMainActorFacing,
    (u32) cmdFixSubActorFacing,
    (u32) cmdSetMainActorAnimation,
    (u32) cmdSetSubActorAnimation,
    (u32) cmdResumeMainActorAnimation,
    (u32) cmdResumeSubActorAnimation,
    (u32) cmdPauseMainActorAnimation,
    (u32) cmdPauseSubActorAnimation,
    (u32) cmdSetMainActorCell,
    (u32) cmdSetSubActorCell,
    (u32) cmdUnfreezeMainActor,
    (u32) cmdUnfreezeSubActor,
    (u32) cmdFreezeMainActor,
    (u32) cmdFreezeSubActor,
    (u32) cmdShowMainActor,
    (u32) cmdShowSubActor,
    (u32) cmdHideMainActor,
    (u32) cmdHideSubActor,
    (u32) cmdClearMainActorFlag20000,
    (u32) cmdClearSubActorFlag20000,
    (u32) cmdEnableMainActorFlag20000,
    (u32) cmdEnableSubActorFlag20000,
    (u32) cmdWalkMainActorBy,
    (u32) cmdWalkSubActorBy,
    (u32) cmdWalkMainActorToActor,
    (u32) cmdWalkSubActorToActor,
    (u32) cmdEndMainActor,
    (u32) cmdEndSubActor,
    (u32) cmdSetMainMapColor,
    (u32) cmdSetSubMapColor,
    (u32) cmdSetMainActorPriority,
    (u32) cmdSetSubActorPriority,
    (u32) cmdSetMainActorUnk82,
    (u32) cmdSetSubActorUnk82,
    (u32) cmdRandomToVar,
    (u32) cmdOpenMarkerTextBox,
    (u32) cmdStartMainActorTimedSprite,
    (u32) cmdOpenMarkerTextBoxWithMode,
    (u32) cmdStartThread,
    (u32) cmdStartThreadFromOperand,
    (u32) cmdStartChildThread,
    (u32) cmdStartChildThreadWithSprites,
    (u32) cmdWaitForChildSlot,
    (u32) cmdWaitForScriptThreadUsed,
    (u32) cmdFadeMainScreenPalettesIn,
    (u32) cmdFadeSubScreenPalettesIn,
    (u32) cmdFadeMainScreenPalettesOut,
    (u32) cmdFadeSubScreenPalettesOut,
    (u32) cmdWaitForMainScreenPaletteFade,
    (u32) cmdWaitForSubScreenPaletteFade,
    (u32) cmdWalkMainActorToRectCenter,
    (u32) cmdWalkSubActorToRectCenter,
    (u32) cmdWalkMainActorAcrossToRect,
    (u32) cmdWalkSubActorToRectX,
    (u32) cmdWalkMainActorToRectY,
    (u32) cmdWalkSubActorToRectY,
    (u32) cmdSetMainMapStateValue,
    (u32) cmdSetSubMapStateValue,
    (u32) cmdStartSubActorTask,
    (u32) cmdStartSubMapSpriteTask,
    (u32) cmdStopMainActorRoute,
    (u32) cmdStopSubActorRoute,
    (u32) cmdShowMainMessage,
    (u32) cmdShowSubMessage,
    (u32) cmdCloseMainMessage,
    (u32) cmdCloseSubMessage,
    (u32) cmdPrintMainMessageText,
    (u32) cmdPrintSubMessageText,
    (u32) cmdWaitForButtons,
    (u32) cmdSuspendChildThread,
    (u32) cmdWakeChildThread,
    (u32) cmdPauseMainPaletteEffects,
    (u32) cmdPauseSubPaletteEffects,
    (u32) cmdResumeMainPaletteEffects,
    (u32) cmdResumeSubPaletteEffects,
    (u32) cmdJumpIfAnyFlagDiffers,
    (u32) cmdJumpUnlessAnyFlagsMatch,
    (u32) cmdCreateThreadMainSprite,
    (u32) cmdCreateThreadSubSprite,
    (u32) cmdSetThreadSpritePos,
    (u32) cmdMoveThreadSprites,
    (u32) cmdFreeThreadSprites,
    (u32) cmdStartSpriteCurveMove,
    (u32) cmdSetThreadSpriteAnim,
    (u32) cmdWaitForMainSpriteGone,
    (u32) cmdReleaseThreadSprites,
    (u32) cmdJumpAheadIfVarEqualsAndWait,
    (u32) cmdChooseFromTextPair,
    (u32) cmdAddDigimonToParty,
    (u32) cmdGiveItem,
    (u32) cmdJumpUnlessCanAddItem,
    (u32) cmdJumpUnlessItemState,
    (u32) cmdWalkMainActorToActorOffset,
    (u32) cmdWalkSubActorToActorOffset,
    (u32) cmdReloadField,
    (u32) cmdSetGlobal9And27To1,
    (u32) cmdSetShopMode,
    (u32) cmdBeginMainScreenEvent,
    (u32) cmdBeginSubScreenEvent,
    (u32) cmdUnfreezeMainActors,
    (u32) cmdUnfreezeSubActors,
    (u32) cmdStartSubActorTimedSprite,
    (u32) cmdScrollMainMapTo,
    (u32) cmdScrollSubMapTo,
    (u32) cmdScrollMainMapBy,
    (u32) cmdScrollSubMapBy,
    (u32) cmdWaitForMainMapScroll,
    (u32) cmdWaitForSubMapScroll,
    (u32) cmdOpenFarmScreen,
    (u32) cmdCloseFarmScreen,
    (u32) cmdNoopD8,
    (u32) cmdNoopD9,
    (u32) cmdStartMainActorPaletteFlashFixed,
    (u32) cmdStartSubActorPaletteFlashFixed,
    (u32) cmdStopMainActorPaletteFlash,
    (u32) cmdStopSubActorPaletteFlashChecked,
    (u32) cmdStartMainActorPaletteFlash,
    (u32) cmdStartSubActorPaletteFlashChecked,
    (u32) cmdFinishChildThreadAfterCurve,
    (u32) cmdReturnToField,
    (u32) cmdSetGlobal9And27To3,
    (u32) cmdStartBattle,
    (u32) cmdJumpUnlessGlobal22Zero,
    (u32) cmdJumpUnlessGlobal22One,
    (u32) cmdSetBattleFlags,
    (u32) cmdSetBattleBackground,
    (u32) cmdSetBattleMusic,
    (u32) cmdSetBattleParameters,
    (u32) cmdHealParty,
    (u32) cmdSaveBgm,
    (u32) cmdRestoreBgm,
    (u32) cmdShowMainDigimonBankMessage,
    (u32) cmdShowSubDigimonBankMessage,
    (u32) cmdShowMainDigimonDialogue,
    (u32) cmdShowSubDigimonDialogue,
    (u32) cmdGetMainActorPosition,
    (u32) cmdGetSubActorPosition,
    (u32) cmdShowMainDigimonExtraMessage,
    (u32) cmdShowSubDigimonExtraMessage,
    (u32) cmdSetChildVar,
    (u32) cmdCopyChildVar,
    (u32) cmdAddChildVar,
    (u32) cmdSubtractChildVar,
    (u32) cmdStartMainMapScrolling,
    (u32) cmdStartSubMapScrolling,
    (u32) cmdWaitForEventFlag,
    (u32) cmdNoopFC,
    (u32) cmdSaveThenRestoreSubMap,
    (u32) cmdClearMapEventFlags,
    (u32) cmdRunSaveTaskWithResult,
    (u32) cmdGetDigimonUnk1D,
    (u32) cmdShowMainDigimonMessage,
    (u32) cmdShowSubDigimonMessage,
    (u32) cmdShowMainDigimonStageMessage,
    (u32) cmdShowSubDigimonStageMessage,
    (u32) cmdJumpIfGameFlagState,
    (u32) cmdChooseFromDigimonText,
    (u32) cmdJumpUnlessSaveRankAtLeast,
    (u32) cmdJumpUnlessQuestConditionMet,
    (u32) cmdRemoveItemAndSetName,
    (u32) cmdAddSaveUnk3E38,
    (u32) cmdAdvanceSaveRank,
    (u32) cmdAddMoney,
    (u32) cmdGetDigimonPlace,
    (u32) cmdAskTwoAnswerQuestion,
    (u32) cmdCloseMessageWindow,
    (u32) cmdOpenListMenu,
    (u32) cmdResetMainMapHitTracker,
    (u32) cmdResetSubMapHitTracker,
    (u32) cmdShowFarmResults,
    (u32) cmdShowMainActorExtra,
    (u32) cmdShowSubActorExtra,
    (u32) cmdHideMainActorExtra,
    (u32) cmdHideSubActorExtra,
    (u32) cmdPrintMainMessageConditional,
    (u32) cmdPrintSubMessageConditional,
    (u32) cmdSlideInMainScreenWindow,
    (u32) cmdSlideInSubScreenWindow,
    (u32) cmdSlideOutMainScreenWindow,
    (u32) cmdSlideOutSubScreenWindow,
    (u32) cmdCreateMainScreenWindow,
    (u32) cmdCreateSubScreenWindow,
    (u32) cmdStartMainPaletteFlash,
    (u32) cmdStartSubPaletteFlash,
    (u32) cmdStopMainPaletteFlash,
    (u32) cmdStopSubPaletteFlash,
    (u32) cmdOpenShop,
    (u32) cmdStartChoiceMenu,
    (u32) cmdCloseChoiceMenu,
    (u32) cmdOpenChoiceMenu,
    (u32) cmdStopMainMapTask,
    (u32) cmdStopSubMapTask,
    (u32) cmdCloseMessagesAndFadeIn,
    (u32) cmdSetGlobal9And27To4,
    (u32) cmdStartTradeExchange,
    (u32) cmdJumpIfOperandsEqual,
    (u32) cmdShiftMainScreenPaletteUp,
    (u32) cmdShiftSubScreenPaletteUp,
    (u32) cmdShiftMainScreenPaletteDown,
    (u32) cmdShiftSubScreenPaletteDown,
    (u32) cmdRunFadeScreenProgram,
    (u32) cmdSetGlobal9And27To13,
    (u32) cmdStartLinkBattle,
    (u32) cmdSetFarmScreenSpriteAnim,
    (u32) cmdAdvanceDayAndResetFarm,
    (u32) cmdJumpUnlessSoftReset,
    (u32) cmdGotoInThread,
    (u32) cmdAlignPartyMainActors,
    (u32) cmdAlignPartySubActors,
    (u32) cmdEnterPlayerName,
    (u32) cmdEnterFarmGroupName,
    (u32) cmdOpenNameEntryKind4,
    (u32) cmdStartNameEntryFlow,
    (u32) cmdFadeMainScreenPaletteToColorOut,
    (u32) cmdFadeSubScreenPaletteToColorOut,
    (u32) cmdCreateFarm,
    (u32) cmdEnterDigimonName,
    (u32) cmdSetMainActorOamPriority,
    (u32) cmdSetSubActorOamPriority,
    (u32) cmdRandomRangeToVar,
    (u32) cmdLoadMainScreenBgLayer,
    (u32) cmdLoadSubScreenBgLayer,
    (u32) cmdFadeMainScreenSlotIn,
    (u32) cmdFadeSubScreenSlotIn,
    (u32) cmdFadeMainScreenSlotOut,
    (u32) cmdFadeSubScreenSlotOut,
    (u32) cmdSetMainBgScroll,
    (u32) cmdSetSubBgScroll,
    (u32) cmdScrollMainBg,
    (u32) cmdScrollSubBg,
    (u32) cmdFadeSubScreenIn,
    (u32) cmdFadeMainScreenIn,
    (u32) cmdFadeSubScreenOut,
    (u32) cmdFadeMainScreenOut,
    (u32) cmdJumpAndWaitIfFlag,
    (u32) cmdJumpUnlessButtonOrTappedSprite,
    (u32) cmdAddSpeciesCountAndSetFlag,
    (u32) cmdJumpUnlessStageCount,
    (u32) cmdJumpUnlessPartyHasSpecies,
    (u32) cmdJumpUnlessTouchedIn,
    (u32) cmdSuspend,
    (u32) cmdWakeParent,
    (u32) cmdRunScreenProgram,
    (u32) cmdResetGame,
    (u32) cmdAddNameEntryDigimonUnk70,
    (u32) cmdStoreFirstSetEventFlag,
    (u32) cmdGiveFarmItem,
    (u32) cmdUpdateQuestEventFlags,
    (u32) cmdStoreProgressValue,
    (u32) cmdFadeMainPaletteInPaced,
    (u32) cmdFadeSubPaletteInPaced,
    (u32) cmdFadeMainPaletteOutPaced,
    (u32) cmdFadeSubPaletteOutPaced,
    (u32) cmdJumpIfGoodsFull,
    (u32) cmdClearInput,
    (u32) cmdSaveGame,
    (u32) cmdSetEventFlagAndRecord,
    (u32) cmdClearEventChainAtFlag59,
};

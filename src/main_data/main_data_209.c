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
extern u8 func_02087adc[];
extern u8 func_02087b14[];
extern u8 cmdResetGame[];
extern u8 func_02087ca0[];
extern u8 cmdWakeParent[];
extern u8 cmdSuspend[];
extern u8 cmdJumpUnlessTouchedIn[];
extern u8 func_02087e04[];
extern u8 func_02087e74[];
extern u8 func_02087ed4[];
extern u8 func_02087f00[];
extern u8 func_02087f20[];
extern u8 func_02087f5c[];
extern u8 cmdFadeMainScreenOut[];
extern u8 cmdFadeSubScreenOut[];
extern u8 cmdFadeMainScreenIn[];
extern u8 cmdFadeSubScreenIn[];
extern u8 cmdScrollSubBg[];
extern u8 cmdScrollMainBg[];
extern u8 cmdSetSubBgScroll[];
extern u8 cmdSetMainBgScroll[];
extern u8 func_0208880c[];
extern u8 func_020888b8[];
extern u8 func_02088db4[];
extern u8 func_02088e60[];
extern u8 func_02088f0c[];
extern u8 func_02088fd4[];
extern u8 func_0208909c[];
extern u8 func_020890d0[];
extern u8 func_02089130[];
extern u8 func_02089188[];
extern u8 cmdEnterPlayerName[];
extern u8 func_0208924c[];
extern u8 func_02089280[];
extern u8 func_02089604[];
extern u8 func_02089650[];
extern u8 func_0208968c[];
extern u8 func_020896c8[];
extern u8 func_02089754[];
extern u8 func_020897e0[];
extern u8 func_020898c0[];
extern u8 func_02089bd8[];
extern u8 func_02089c74[];
extern u8 func_02089f48[];
extern u8 func_02089fec[];
extern u8 func_0208a090[];
extern u8 func_0208a184[];
extern u8 func_0208a278[];
extern u8 func_0208a31c[];
extern u8 func_0208a6ec[];
extern u8 func_0208a72c[];
extern u8 func_0208a744[];
extern u8 func_0208ade0[];
extern u8 func_0208ae28[];
extern u8 func_0208af6c[];
extern u8 func_0208b010[];
extern u8 func_0208b04c[];
extern u8 func_0208b068[];
extern u8 func_0208b080[];
extern u8 func_0208b40c[];
extern u8 func_0208b5a0[];
extern u8 func_0208b62c[];
extern u8 func_0208bd28[];
extern u8 func_0208be30[];
extern u8 func_0208be70[];
extern u8 func_0208bee4[];
extern u8 func_0208bf2c[];
extern u8 func_0208bf80[];
extern u8 func_0208bfd4[];
extern u8 func_0208c05c[];
extern u8 func_0208c0e4[];
extern u8 func_0208c118[];
extern u8 func_0208c474[];
extern u8 func_0208c5a0[];
extern u8 func_0208c658[];
extern u8 func_0208c710[];
extern u8 func_0208c748[];
extern u8 func_0208c7a0[];
extern u8 cmdRestoreBgm[];
extern u8 cmdSaveBgm[];
extern u8 func_0208c84c[];
extern u8 func_0208c864[];
extern u8 func_0208c8c8[];
extern u8 func_0208c8e4[];
extern u8 func_0208c904[];
extern u8 func_0208c924[];
extern u8 func_0208c960[];
extern u8 func_0208c99c[];
extern u8 cmdStartBattle[];
extern u8 func_0208ca28[];
extern u8 func_0208ca5c[];
extern u8 func_0208ca64[];
extern u8 func_0208cdbc[];
extern u8 func_0208ce0c[];
extern u8 func_0208ce40[];
extern u8 func_0208d084[];
extern u8 func_0208d0b8[];
extern u8 func_0208d108[];
extern u8 func_0208d140[];
extern u8 func_0208d170[];
extern u8 func_0208d18c[];
extern u8 func_0208d1c4[];
extern u8 func_0208d1e8[];
extern u8 func_0208d20c[];
extern u8 func_0208d248[];
extern u8 func_0208d250[];
extern u8 func_0208d258[];
extern u8 func_0208d2a8[];
extern u8 func_0208d4a0[];
extern u8 func_0208d550[];
extern u8 func_0208d610[];
extern u8 func_0208d628[];
extern u8 func_0208d660[];
extern u8 func_0208d6c8[];
extern u8 func_0208d7c8[];
extern u8 func_0208d818[];
extern u8 func_0208d8b8[];
extern u8 func_0208d928[];
extern u8 func_0208da14[];
extern u8 func_0208db00[];
extern u8 func_0208db90[];
extern u8 func_0208dc20[];
extern u8 func_0208dc3c[];
extern u8 func_0208dc58[];
extern u8 func_0208dc74[];
extern u8 func_0208dc90[];
extern u8 func_0208dcb4[];
extern u8 func_0208dcd8[];
extern u8 func_0208dd14[];
extern u8 func_0208dd4c[];
extern u8 func_0208dd80[];
extern u8 func_0208ddd4[];
extern u8 func_0208de28[];
extern u8 func_0208de80[];
extern u8 func_0208dec8[];
extern u8 func_0208dfc8[];
extern u8 func_0208e0c8[];
extern u8 func_0208e158[];
extern u8 func_0208e1e8[];
extern u8 func_0208e260[];
extern u8 func_0208e2d8[];
extern u8 func_0208e3b0[];
extern u8 func_0208ef20[];
extern u8 func_0208ef8c[];
extern u8 func_0208f120[];
extern u8 func_0208f1ac[];
extern u8 func_0208f238[];
extern u8 func_0208f28c[];
extern u8 func_0208f2e0[];
extern u8 func_0208f338[];
extern u8 func_0208f390[];
extern u8 func_0208f3ec[];
extern u8 func_0208f448[];
extern u8 func_0208f4e4[];
extern u8 func_0208f580[];
extern u8 func_0208f5bc[];
extern u8 func_0208f6d8[];
extern u8 func_0208f6fc[];
extern u8 func_0208f720[];
extern u8 func_0208f754[];
extern u8 func_0208f868[];
extern u8 func_0208f888[];
extern u8 func_0208f8a8[];
extern u8 cmdWaitForChildSlot[];
extern u8 func_0208f908[];
extern u8 cmdStartChildThread[];
extern u8 func_0208fa20[];
extern u8 cmdStartThread[];
extern u8 func_0208fb38[];
extern u8 func_0208fbe8[];
extern u8 func_0208fccc[];
extern u8 func_0208fd5c[];
extern u8 func_0208fdd8[];
extern u8 func_0208fe14[];
extern u8 func_0208fe94[];
extern u8 func_0208ff08[];
extern u8 func_0208ff7c[];
extern u8 cmdSubtractFromGlobal[];
extern u8 cmdAddToGlobal[];
extern u8 cmdWaitForGlobal[];
extern u8 cmdSetGlobal[];
extern u8 cmdCopyGlobalToVar[];
extern u8 func_02090274[];
extern u8 func_020902d0[];
extern u8 func_0209036c[];
extern u8 func_020903b8[];
extern u8 func_02090760[];
extern u8 func_020907c4[];
extern u8 func_020907fc[];
extern u8 func_020908ec[];
extern u8 func_02090904[];
extern u8 func_02090940[];
extern u8 func_0209097c[];
extern u8 func_020909b0[];
extern u8 func_02090a30[];
extern u8 func_02090a98[];
extern u8 func_02090b08[];
extern u8 func_02090b60[];
extern u8 func_02090bf4[];
extern u8 func_02090c70[];
extern u8 func_02090ce0[];
extern u8 func_02090d38[];
extern u8 func_02090dd0[];
extern u8 func_02090e50[];
extern u8 func_02090e9c[];
extern u8 func_02090ed0[];
extern u8 func_02090f1c[];
extern u8 func_02090f50[];
extern u8 func_02090f9c[];
extern u8 func_02090fd0[];
extern u8 func_0209101c[];
extern u8 func_02091050[];
extern u8 func_0209109c[];
extern u8 func_020910d0[];
extern u8 func_0209111c[];
extern u8 func_02091150[];
extern u8 func_0209119c[];
extern u8 func_020911d0[];
extern u8 func_0209121c[];
extern u8 func_02091250[];
extern u8 func_020912c4[];
extern u8 func_02091320[];
extern u8 func_0209136c[];
extern u8 func_020913a0[];
extern u8 func_020913ec[];
extern u8 func_02091420[];
extern u8 func_02091494[];
extern u8 func_020914f0[];
extern u8 func_0209153c[];
extern u8 func_02091570[];
extern u8 func_020915bc[];
extern u8 func_020915f0[];
extern u8 func_02091634[];
extern u8 func_02091660[];
extern u8 func_0209168c[];
extern u8 func_020916a4[];
extern u8 func_020916d0[];
extern u8 func_020916e8[];
extern u8 func_0209172c[];
extern u8 func_02091758[];
extern u8 func_02091784[];
extern u8 func_0209179c[];
extern u8 func_020917c8[];
extern u8 func_020917e0[];
extern u8 func_02091828[];
extern u8 func_02091858[];
extern u8 func_020918ac[];
extern u8 func_020918e8[];
extern u8 func_02091914[];
extern u8 func_0209192c[];
extern u8 func_020919d0[];
extern u8 func_02091a5c[];
extern u8 func_02091b00[];
extern u8 func_02091b8c[];
extern u8 func_02091bb8[];
extern u8 func_02091bd0[];
extern u8 func_02091c40[];
extern u8 func_02091c88[];
extern u8 func_02091cd4[];
extern u8 func_02091d08[];
extern u8 func_02091d84[];
extern u8 func_02091de8[];
extern u8 func_02091e28[];
extern u8 func_02091e50[];
extern u8 func_02091ee0[];
extern u8 func_02091f58[];
extern u8 func_02091fe8[];
extern u8 func_02092060[];
extern u8 func_020920ac[];
extern u8 func_020920e0[];
extern u8 func_0209214c[];
extern u8 func_020921a0[];
extern u8 func_02092204[];
extern u8 func_0209224c[];
extern u8 func_0209235c[];
extern u8 func_02092454[];
extern u8 func_02092590[];
extern u8 func_020926b4[];
extern u8 func_020927f0[];
extern u8 func_02092914[];
extern u8 func_02092a54[];
extern u8 func_02092b7c[];
extern u8 func_02092c38[];
extern u8 func_02092cdc[];
extern u8 func_02092d98[];
extern u8 func_02092e3c[];
extern u8 func_02092ef8[];
extern u8 func_02092f9c[];
extern u8 func_02092fe8[];
extern u8 func_0209301c[];
extern u8 func_02093068[];
extern u8 func_0209309c[];
extern u8 func_020930e8[];
extern u8 func_0209311c[];
extern u8 func_02093198[];
extern u8 func_020931fc[];
extern u8 func_02093270[];
extern u8 func_020932c8[];
extern u8 func_020932e0[];
extern u8 func_020932f8[];
extern u8 func_0209339c[];
extern u8 func_02093440[];
extern u8 func_020935b0[];
extern u8 func_02093714[];
extern u8 func_020938d4[];
extern u8 func_02093a7c[];
extern u8 func_02093a94[];
extern u8 func_02093aac[];
extern u8 func_02093ac4[];
extern u8 func_02093adc[];
extern u8 func_02093b28[];
extern u8 func_02093b5c[];
extern u8 func_02093c68[];
extern u8 func_02093d5c[];
extern u8 func_02093e44[];
extern u8 func_02093f14[];
extern u8 func_02093fe8[];
extern u8 func_020940a4[];
extern u8 func_020940d0[];
extern u8 func_020940e8[];
extern u8 func_02094114[];
extern u8 func_0209412c[];
extern u8 func_02094158[];
extern u8 func_02094170[];
extern u8 func_0209419c[];
extern u8 func_020941b4[];
extern u8 func_020941d8[];
extern u8 func_020942e8[];
extern u8 func_02094398[];
extern u8 func_02094484[];
extern u8 func_0209449c[];
extern u8 func_020944b4[];
extern u8 func_02094534[];
extern u8 func_0209459c[];
extern u8 func_020945d0[];
extern u8 cmdEndThread[];
extern u8 cmdJumpUnlessButtons[];
extern u8 cmdJumpUnlessVarCompares[];
extern u8 cmdSetVar[];
extern u8 func_020948cc[];
extern u8 func_020948f4[];
extern u8 func_0209492c[];
extern u8 func_02094950[];
extern u8 func_0209498c[];
extern u8 cmdPlaySound[];
extern u8 cmdPlayBgm[];
extern u8 func_02094a28[];
extern u8 cmdJumpUnlessFlagIs[];
extern u8 cmdClearLocalFlag[];
extern u8 cmdSetLocalFlag[];
extern u8 cmdClearFlag[];
extern u8 cmdSetFlag[];
extern u8 func_02094b7c[];
extern u8 cmdRandom[];
extern u8 cmdSleep[];
extern u8 cmdGotoInThread[];
extern u8 cmdGoto[];
extern u8 cmdReturn[];
extern u8 cmdCall[];
extern u8 cmdJumpAhead[];
extern u8 cmdJumpAndWaitIfFlag[];
extern u8 func_02094d64[];
extern u8 cmdJumpAheadAndWait[];
extern u8 cmdJumpBackAndWait[];
extern u8 func_0209c418[];
extern u8 func_0209ca70[];
extern u8 func_0209cab0[];
extern u8 isStaffRollDone[];
extern u8 startStaffRoll[];

u32 data_02136684[4] = {
    (u32) func_0209ca70,
    (u32) startTrainingExchange,
    (u32) func_0209cab0,
    (u32) startStaffRoll,
};
u32 data_02136694[4] = {
    (u32) func_0209c418,
    (u32) isExchangeEnded,
    (u32) func_0209c418,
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
    (u32) func_02094a28,
    (u32) cmdPlayBgm,
    (u32) cmdPlaySound,
    (u32) func_0209498c,
    (u32) func_020948cc,
    (u32) func_02094950,
    (u32) func_0209492c,
    (u32) func_020948f4,
    (u32) cmdSetVar,
    (u32) cmdJumpUnlessVarCompares,
    (u32) cmdJumpUnlessButtons,
    (u32) cmdEndThread,
    (u32) func_0209459c,
    (u32) func_02094158,
    (u32) func_0209412c,
    (u32) func_02094534,
    (u32) func_020944b4,
    (u32) func_02094114,
    (u32) func_020940d0,
    (u32) func_02093fe8,
    (u32) func_02093f14,
    (u32) func_02093e44,
    (u32) func_02093d5c,
    (u32) func_02093c68,
    (u32) func_02093b5c,
    (u32) func_02093ac4,
    (u32) func_02093aac,
    (u32) func_020938d4,
    (u32) func_02093714,
    (u32) func_020935b0,
    (u32) func_02093440,
    (u32) func_02090274,
    (u32) cmdCopyGlobalToVar,
    (u32) cmdSetGlobal,
    (u32) cmdWaitForGlobal,
    (u32) cmdAddToGlobal,
    (u32) cmdSubtractFromGlobal,
    (u32) func_0208ff7c,
    (u32) func_0208ff08,
    (u32) func_0208fe94,
    (u32) func_0208fe14,
    (u32) func_020932e0,
    (u32) func_020932c8,
    (u32) func_02093270,
    (u32) func_020931fc,
    (u32) func_02093a94,
    (u32) func_02093a7c,
    (u32) func_02093198,
    (u32) func_0209311c,
    (u32) func_020930e8,
    (u32) func_0209309c,
    (u32) func_02093068,
    (u32) func_0209301c,
    (u32) func_02092fe8,
    (u32) func_02092f9c,
    (u32) func_02092ef8,
    (u32) func_02092e3c,
    (u32) func_02092204,
    (u32) func_020921a0,
    (u32) func_0209214c,
    (u32) func_020920e0,
    (u32) func_020920ac,
    (u32) func_02092060,
    (u32) func_02091d84,
    (u32) func_02091d08,
    (u32) func_02091c40,
    (u32) func_02091bd0,
    (u32) func_02091bb8,
    (u32) func_02091b8c,
    (u32) func_02091b00,
    (u32) func_02091a5c,
    (u32) func_020919d0,
    (u32) func_0209192c,
    (u32) func_02091914,
    (u32) func_020918e8,
    (u32) func_020918ac,
    (u32) func_02091858,
    (u32) func_02091828,
    (u32) func_020917e0,
    (u32) func_020917c8,
    (u32) func_0209179c,
    (u32) func_02091784,
    (u32) func_02091758,
    (u32) func_0209172c,
    (u32) func_020916e8,
    (u32) func_020916d0,
    (u32) func_020916a4,
    (u32) func_0209168c,
    (u32) func_02091660,
    (u32) func_02091634,
    (u32) func_020915f0,
    (u32) func_020915bc,
    (u32) func_02091570,
    (u32) func_0209153c,
    (u32) func_020914f0,
    (u32) func_02091494,
    (u32) func_02091420,
    (u32) func_020913ec,
    (u32) func_020913a0,
    (u32) func_0209136c,
    (u32) func_02091320,
    (u32) func_020912c4,
    (u32) func_02091250,
    (u32) func_0209121c,
    (u32) func_020911d0,
    (u32) func_0209119c,
    (u32) func_02091150,
    (u32) func_0209111c,
    (u32) func_020910d0,
    (u32) func_0209109c,
    (u32) func_02091050,
    (u32) func_0209101c,
    (u32) func_02090fd0,
    (u32) func_02090f9c,
    (u32) func_02090f50,
    (u32) func_02092d98,
    (u32) func_02092cdc,
    (u32) func_02092c38,
    (u32) func_02092b7c,
    (u32) func_02093b28,
    (u32) func_02093adc,
    (u32) func_02090dd0,
    (u32) func_02090d38,
    (u32) func_02090ce0,
    (u32) func_02090c70,
    (u32) func_02090b08,
    (u32) func_02090a98,
    (u32) func_0208fdd8,
    (u32) func_0208fd5c,
    (u32) func_0208fbe8,
    (u32) func_0208fccc,
    (u32) cmdStartThread,
    (u32) func_0208fa20,
    (u32) cmdStartChildThread,
    (u32) func_0208f908,
    (u32) cmdWaitForChildSlot,
    (u32) func_0208f8a8,
    (u32) func_0208f888,
    (u32) func_0208f868,
    (u32) func_0208f6fc,
    (u32) func_0208f6d8,
    (u32) func_0208f28c,
    (u32) func_0208f238,
    (u32) func_02092a54,
    (u32) func_02092914,
    (u32) func_020927f0,
    (u32) func_020926b4,
    (u32) func_02092590,
    (u32) func_02092454,
    (u32) func_02090a30,
    (u32) func_020909b0,
    (u32) func_020940a4,
    (u32) func_020940e8,
    (u32) func_02091cd4,
    (u32) func_02091c88,
    (u32) func_0208f1ac,
    (u32) func_0208f120,
    (u32) func_0208ef8c,
    (u32) func_0208ef20,
    (u32) func_0208a31c,
    (u32) func_0208a278,
    (u32) func_0208dd14,
    (u32) func_0208dcb4,
    (u32) func_0208dc90,
    (u32) func_0208dc74,
    (u32) func_0208dc58,
    (u32) func_0208dc3c,
    (u32) func_0208dc20,
    (u32) func_0208db90,
    (u32) func_0208db00,
    (u32) func_0208da14,
    (u32) func_0208d928,
    (u32) func_0208d8b8,
    (u32) func_0208d818,
    (u32) func_0208d7c8,
    (u32) func_0208d6c8,
    (u32) func_0208d660,
    (u32) func_0208d628,
    (u32) func_0208d610,
    (u32) func_02094d64,
    (u32) func_0208d4a0,
    (u32) func_0209097c,
    (u32) func_02090940,
    (u32) func_0209036c,
    (u32) func_020902d0,
    (u32) func_0209235c,
    (u32) func_0209224c,
    (u32) func_0208c474,
    (u32) func_0208ca28,
    (u32) func_0208c118,
    (u32) func_0208c05c,
    (u32) func_0208bfd4,
    (u32) func_0208bf80,
    (u32) func_0208bf2c,
    (u32) func_0208fb38,
    (u32) func_02091fe8,
    (u32) func_02091f58,
    (u32) func_02091ee0,
    (u32) func_02091e50,
    (u32) func_02091e28,
    (u32) func_02091de8,
    (u32) func_0208d2a8,
    (u32) func_0208d258,
    (u32) func_0208d250,
    (u32) func_0208d248,
    (u32) func_0208d1c4,
    (u32) func_0208d18c,
    (u32) func_0208d170,
    (u32) func_0208d140,
    (u32) func_0208d108,
    (u32) func_0208d0b8,
    (u32) func_020945d0,
    (u32) func_0208d084,
    (u32) func_0208ce40,
    (u32) cmdStartBattle,
    (u32) func_0208c960,
    (u32) func_0208c924,
    (u32) func_0208c904,
    (u32) func_0208c8e4,
    (u32) func_0208c8c8,
    (u32) func_0208c864,
    (u32) func_0208c84c,
    (u32) cmdSaveBgm,
    (u32) cmdRestoreBgm,
    (u32) func_0208e260,
    (u32) func_0208e1e8,
    (u32) func_0208e3b0,
    (u32) func_0208e2d8,
    (u32) func_0208c7a0,
    (u32) func_0208c748,
    (u32) func_0208e158,
    (u32) func_0208e0c8,
    (u32) func_0208de80,
    (u32) func_0208de28,
    (u32) func_0208ddd4,
    (u32) func_0208dd80,
    (u32) func_0209419c,
    (u32) func_02094170,
    (u32) func_0208dcd8,
    (u32) func_0208ca5c,
    (u32) func_020942e8,
    (u32) func_020941b4,
    (u32) func_020941d8,
    (u32) func_0208c710,
    (u32) func_0208c658,
    (u32) func_0208c5a0,
    (u32) func_0208dfc8,
    (u32) func_0208dec8,
    (u32) func_0208be70,
    (u32) func_0208d550,
    (u32) func_0208bee4,
    (u32) func_0208b40c,
    (u32) func_020903b8,
    (u32) func_0208b080,
    (u32) func_0208b068,
    (u32) func_0208b04c,
    (u32) func_0208b010,
    (u32) func_0208af6c,
    (u32) func_0208ae28,
    (u32) func_0208ade0,
    (u32) func_0208a744,
    (u32) func_0208a72c,
    (u32) func_0208a6ec,
    (u32) func_02090f1c,
    (u32) func_02090ed0,
    (u32) func_02090e9c,
    (u32) func_02090e50,
    (u32) func_0208a184,
    (u32) func_0208a090,
    (u32) func_02089fec,
    (u32) func_02089f48,
    (u32) func_02089c74,
    (u32) func_02089bd8,
    (u32) func_020898c0,
    (u32) func_020897e0,
    (u32) func_02089754,
    (u32) func_020896c8,
    (u32) func_0208968c,
    (u32) func_02089650,
    (u32) func_0208c0e4,
    (u32) func_0208bd28,
    (u32) func_0208b62c,
    (u32) func_0208b5a0,
    (u32) func_0209449c,
    (u32) func_02094484,
    (u32) func_02094398,
    (u32) func_0208c99c,
    (u32) func_0208ca64,
    (u32) func_0208be30,
    (u32) func_0208f3ec,
    (u32) func_0208f390,
    (u32) func_0208f338,
    (u32) func_0208f2e0,
    (u32) func_02089604,
    (u32) func_0208ce0c,
    (u32) func_0208cdbc,
    (u32) func_0208d20c,
    (u32) func_02089280,
    (u32) func_0208924c,
    (u32) cmdGotoInThread,
    (u32) func_0209339c,
    (u32) func_020932f8,
    (u32) cmdEnterPlayerName,
    (u32) func_02089188,
    (u32) func_02089130,
    (u32) func_0208909c,
    (u32) func_0208f4e4,
    (u32) func_0208f448,
    (u32) func_0208d1e8,
    (u32) func_020890d0,
    (u32) func_02090bf4,
    (u32) func_02090b60,
    (u32) func_02094b7c,
    (u32) func_02088fd4,
    (u32) func_02088f0c,
    (u32) func_02088e60,
    (u32) func_02088db4,
    (u32) func_020888b8,
    (u32) func_0208880c,
    (u32) cmdSetMainBgScroll,
    (u32) cmdSetSubBgScroll,
    (u32) cmdScrollMainBg,
    (u32) cmdScrollSubBg,
    (u32) cmdFadeSubScreenIn,
    (u32) cmdFadeMainScreenIn,
    (u32) cmdFadeSubScreenOut,
    (u32) cmdFadeMainScreenOut,
    (u32) cmdJumpAndWaitIfFlag,
    (u32) func_02087f5c,
    (u32) func_02087f20,
    (u32) func_02087e74,
    (u32) func_02087e04,
    (u32) cmdJumpUnlessTouchedIn,
    (u32) cmdSuspend,
    (u32) cmdWakeParent,
    (u32) func_02087ca0,
    (u32) cmdResetGame,
    (u32) func_02087f00,
    (u32) func_02087ed4,
    (u32) func_02090904,
    (u32) func_020908ec,
    (u32) func_020907fc,
    (u32) func_0208f754,
    (u32) func_0208f720,
    (u32) func_0208f5bc,
    (u32) func_0208f580,
    (u32) func_0208dd4c,
    (u32) func_020907c4,
    (u32) func_02090760,
    (u32) func_02087b14,
    (u32) func_02087adc,
};

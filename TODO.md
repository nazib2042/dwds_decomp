# TODO

Every module of the ROM rebuilds byte for byte (`ninja check`), and every
function written in C matches (`tools/check_matched.py`). The game's code is
cut into files and grouped by the part of the game it runs
([src/README.md](src/README.md)). Only the game is decompiled: the libraries
stay delinked from the original, and the work on them is only to find their
objects and name their functions.

The counts below are from 2026-12-28. Items 12-14 are partial: the inventory
and the work done so far are recorded, but 22 function-bearing ARM9 gap objects
and 236 unnamed library functions remain.

Cross-file declaration ownership also remains partial: the battle-mode code and
its data units now declare shared symbols in owner headers, but declarations
into the generated `src/main_data/*.c` section files and a few consumers still
need owner headers after the data-boundary review. Some `*_SOURCE` headers keep
different caller and definition prototypes where matching depends on the
call-site conversion; those need explicit casts at the call sites before they
can share one declaration.

## Code

- [x] Decompile the game's 1279 functions still delinked from the original:
  873 in the ARM9 program, 42 in overlay 0, 28 in overlay 1, 100 in
  overlay 2, 112 in overlay 5 and 124 in overlay 6. Mark each file
  `complete` in `delinks.txt` once all of it is C.
- [x] Replace m2c's 67 `M2C_FIELD` offsets (in 10 files) with struct
  members, give the parameters and the globals their real types, and drop
  `include/m2c_macros.h`. The 14 in `field/actors/actor_commands.c` and
  `engine/script/actor/props.c` reach `MAIN_MAP_STATE` and `SUB_MAP_STATE`,
  whose `struct MapState` now has the fields.
- [x] Replace the 4 `M2C_FIELD` left in the overlays: the halfword at 0xD0
  of `data_021e0bf8` (`field/map/ov000_021fbb2c.c`) and the save's word at
  0x4438, `SaveData.unk4438` (`farm/farms.c`).
- [x] Make `func_020a14e8` return `struct EnemyData *` and `func_020a1268`
  `struct SkillData *`, and drop their callers' casts.
- [x] Name the `struct Digimon` fields whose meaning the comments already
  give: `unk4` the species, `unk1E` the stage, which is also the food it
  eats a day (its row of `FOOD_PER_STAGE`), `unk22` the abilities,
  `unk48`-`unk4E` attack, defense, spirit and speed, `unk54` the skills.
  These were context-specific field renames, not a single global word
  replacement: the same old tokens remain on unrelated structs, so
  `tools/rename.py` cannot replay them and no table is stored; the diff
  retains the mapping.
- [x] Give every function a short comment saying what it does in the game;
  about 60 have none yet.
- [x] Give the 28 headers that have none a comment at the top saying what
  the module is.
- [x] Split the globals of the `data.h` headers (`include/engine/data.h` and
  one per overlay folder) into the headers of the files that own them, with
  the data split.

## Splitting

- [x] Name the address-based files once their code says what they are: the
  three in `menus/digimon/` (overlay 6), the four in `field/map/` (overlay
  0) and the three in `battle/battle_mode/` (overlay 2), moved with
  `tools/move_sources.py`.
- [x] Check the cuts of the game's code into files: they follow the local
  calls and the `.data` references (the `.rodata` of the game isn't in the
  order of its functions, so it says little). Merge, move or rename the
  files as the code shows what each object is, and give them their
  `.rodata`, `.data` and `.bss`.
- [x] Split overlay 3, the event scripts' data
  (`include/field/event_scripts/event_scripts.h` holds its offset table and
  bytecode).

## Libraries

- [ ] Find the libraries' objects: their blocks of code are known only
  roughly, from how their functions return (see the README). The delinks
  now split 327 objects across ARM9, overlay 4 and the ITCM; 22
  function-bearing ARM9 gap objects still hold 194 library functions and
  stay delinked as dsd gap objects (see the README inventory).
- [ ] Find which libraries are linked in: NitroSDK 3.0 (the file system is
  at `0x020D96EC`), NitroSystem, the Wi-Fi libraries (WiFi SDK 1.0, DWC
  1.0, the GameSpy sources; overlay 4 is DWC), the runtime and its
  soft-float routines at `0x0202BAB0`. The object and function inventory,
  with the unresolved gaps, is in the README, and the renames are in
  `tools/rename_tables/library.txt`. Of the 3,721 library functions in
  those blocks, 3,485 are named and 236 (73 in assigned objects and 163 in
  the gaps) still keep `func_*`; their names remain to be identified.

## Toolchain

- [ ] The libraries' functions end with `ldm sp!, {..., lr}; bx lr`, as
  1.2/sp2p3 and earlier releases build them, where 1.2/sp3 and later pop
  into `pc`. It tells their code from the game's when finding their
  objects and the existing splits use it, but the return pattern alone
  does not settle the remaining object boundaries; check it with local
  calls, relocations, data references and known SDK code.
- [x] Check 1.2/sp3 against 1.2/sp4: sp4 matches all 3,665 game functions.
  An earlier sp3 comparison recorded 3,573 matches and 92 misses; a later
  audit run against a later revision reported 3,575 matches and 90 misses,
  but its output is not kept in the repository and the reason for the
  change was not isolated. The figures are therefore labelled by run
  rather than treated as one snapshot; sp4 is kept.
- [x] dsd's analysis doesn't see the soft-float routines' extra entry
  points (calls into the middle of `func_0202bab0`, `func_0202cfd8`,
  `func_0202dbd8`, `func_0202e00c`, and the fall-through into
  `0x0202E208`); `dsd init` needed `--allow-unknown-function-calls`. Give
  them their own symbols.

## Names

- [x] Name the game's functions from the strings, calls and data they use:
  all 3,665 game functions have names; `tools/rename_tables/game_functions.txt`
  records the 2,105 renames made in this pass.
- [x] Give the save's farm fields and functions the farms' names:
  `SaveData.groupTimer`, `groupOrder`, `groups` and `items` hold the farm
  day's timer, `FARM_ORDER`, `FARMS` and `PLAYER_GOODS`; `getGroup` and
  `getGroupById` find a farm (the second should return `struct Farm *`).

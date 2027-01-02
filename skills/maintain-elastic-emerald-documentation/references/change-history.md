# Elastic Emerald change history

This index records the major custom systems and their commits, with pending additions explicitly labeled. Pending commit labels were reconciled against local history through `64a71d14bc` (November 3, 2026); this was a commit-attribution review, not a new full-history gameplay audit. It draws on the existing project feature/AI references and local Git history. It covers major gameplay, content, and tooling changes; routine individual learnset, encounter, trainer, and balance edits are not exhaustively listed. The inherited Expansion changelog remains separate.

Entries briefly describe additions, changes, and repairs and retain their commit IDs. Keep entries descriptive; actionable merge guidance belongs in the [upgrade notes](../../merge-upgrade-helper/references/upstream-upgrades.md). The [custom feature reference](feature-reference.md) describes current functionality, the [AI summary](../../modify-elastic-emerald-ai-logic/references/behavior-summary.md) covers individual scoring rules, and the [documentation skill](../SKILL.md) records the documentation maintenance workflow.

## Newest changes

- **Commit # pending** Corrected Z-A learnsets for Eevee and eight families with separate forms, restoring missing teachables and removing misassigned form compatibility.

- **Commit # pending** Made learnable move generation track PoryMoves inputs and generator changes with stable output ordering.

- **Commit # pending** Restored historical U-turn teachable compatibility for Sirfetch’d and Golisopod.

- **Commit # pending** Stopped ordinary AI attack estimates from assuming five variable hits and increased safe Sand Veil setup incentives.

- **Commit # pending** Prevented battle debug Pokémon portraits from overwriting icon palettes.

- **Commit # c02ff8aafb** Pinch healing berry descriptions identify the nature stat penalty that causes confusion.

- **Commit # c02ff8aafb** Removed Escape Ropes from shops and kept the Granite Cave 1F pickup. Other overworld copies temporarily give Plain Bottle Caps.

- **Commit # a7fbf6bb41** Limited stalled switches to matching self-drops, offensive drops against critical-hit immunity, and named defensive walls. Singles replacements must survive entry and improve damage.

- **Commit # ab64058784** Updated Elastic test fixtures for current tutor, trade and Tier Points rules and stabilized battle damage, AI and Speed scenarios.

- **Commit # ab64058784** Restored Pay Day coins from both sides to the winner and included them in whiteout losses before Happy Hour and the wallet cap.

- **Commit # ab64058784** Trainers favor Happy Hour below a KO. Either side can double prize money and whiteout losses once per battle.

- **Commit # ab64058784** Counted single-use healing when scoring offensive stat drops and fixed half-HP Berry Juice activation in switch-in estimates.

- **Commit # 5a33c972e7** Gave singles setup a chance to benefit from one attack lost to infatuation or confusion.

- **Commit # pending** Repaired malformed Elastic tutor JSON blocking learnset regeneration.

- **Commit # 5a33c972e7** Accounted for Leftovers and Shell Bell timing when scoring setup and offensive stat drops.

- **Commit # 5a33c972e7** Matched Ayumu’s Skitty and Stufful to their documented IVs and held items.

- **Commit # 5a33c972e7** Prevented insufficient-damage switches when status utility or an effective setup move can justify staying in.

- **Commit # pending** Shared AI Dmg across both battle menus and condensed ability columns when fewer than two options affect the ranges.

- **Commit # pending** Fixed the Chi Strike test's loop-variable collision that prevented the test build from compiling.

- **Commit # c16ea6f08b** Credited Fake Tears for extra damage in losing matchups, counted single-use healing during setup and favored useful Cute Charm tactics on Ayumu’s sets.

- **Commit # 02f52f339a** Made Thief and Covet transfer held items to their user, block wild theft in Resource Mode, and restore the user's original item after trainer battles.

- **Commit # pending** Adjusted Unreleased spreadsheet row heights for wrapped text and added a formatting-only moveset refresh.

- **Commit # pending** Restored 40% flavor Berry healing and confined Sweet Scent's double-battle chance to its immediate encounter.

- **Commit # pending** Placed new item rows in gameplay order, separated moveset categories and restored later Tech Tutor unlocks from runtime badge checks.

- **Commit # pending** Fixed scoped Poryscript gift extraction and outdated TM splits. Added source-backed beach items, gifts, trades and read-back checks for the three Unreleased tabs.

- **Commit # pending** Restored Electro Ball's interpolated Speed scaling and Punishment's Defense-stage bypass lost in the 1.12.0 merge, including Big Pecks and calculator parity. Restored Assurance's accuracy floor lost in the 1.13 conflict cleanup.

- **Commits 25320ebd8f, 9e7c73d18e** Applied Center tutor restrictions through the League, preserved follower-only Draco Meteor compatibility and aligned the moves spreadsheet and follower offers at level 50 by default.

- **Commit 25320ebd8f** Added the Triumph ribbon ceremony, Slateport’s one-time Ability Patch and follower Draco Meteor lessons with permanent relearning.

- **Commit a24bcda607** — Trainer AI temporarily respects revealed interception and retaliation moves, pauses decay on unopposed turns, and weighs damage lost to screen removal.

Use **Commit # pending** until the implementation commit ID is verified, then replace the label with that ID.
- **Commit # pending** Added level-based Pickup rewards, follower gifts with shared pool limits and Resource Mode allowances. Trainer cleanup now preserves post-battle finds in previously empty slots.
- **Commit # pending** Move analysis resolves family type macros for the Jigglypuff and Clefairy lines and base Rotom.
- **Commit # pending** NPC trades protect Monotype lines and box over-cap arrivals in Tiered Mode. Corrected the Rustboro and Cinnabar trade arguments.
- **Commit # pending** Limited Expert Belt OHKO results to super-effective matchups.
- **Commit # pending** Corrected Knock Off thresholds for forms that require a held item.
- **Commit # pending** Restored the configured 30% Gem boost. OHKO reports group equivalent forms and compare Gems and Expert Belt with other boosters.
- **Commit # pending** Restored the Ice Defense boost in hail and added actual form, ability and weather thresholds to the OHKO helper.
- **Commit # pending** OHKO reports now rank physical and special attacks separately across boosted, neutral and lowered stats.
- **Commit # pending** Added the OHKO threshold helper, raised Hard Press to 110 BP at full HP in battle and the calculator, and repaired malformed Elastic tutor JSON.
- **Commit # c5f16f6010** Raised base HP to 60 for all Tyrogue evolutions, Punching Glove power to 1.15× and Shell Bell recovery to 1/6 of damage dealt. Updated the duel model and generalized matchup guidance.
- **Commit # c5f16f6010** Registered the matchup analysis skill and separated project and historical duel presets. EVless analysis now clears both sides.
- **Commit # 1096cf8d40** Restored the Monotype base catch rate minimum of 75 outside the Safari Zone. Oldale residents now explain training, capture, and move services for the player's settings.

- **Commit # c53c26880f** Moved the Pokémon Center helper’s five choices above the welcome dialogue.

- **Commit # 343cdd31c1** Darmanitan costs are independent of Restricted Mode and battle form. Galarian Gorilla Tactics costs 6 and Zen Mode costs 5. Unovan Sheer Force costs 5 and Zen Mode costs 4.
- **Commit # 343cdd31c1** Psych Guard now also averages the foe’s Special Attack with the user’s Special Attack.
- **Commit # a34f83b76a** Added Cheer, Nap Chain and Psych Guard. Smart switching against Yawn is singles-only and requires known personal protection on the current awake, unfrozen opponent.
- **Commit # 31a483653c** Focus Punch interruptions now count as flinches for Steadfast. Inner Focus still prevents interruption.
- **Commit # pending** Added an optional playtesting flag to clear caught status on successful release.
- **Commit # pending** Increased bite rates and doubled reel windows. Monotype fishing now respects each rod’s slots and reports unavailable catches while preserving Suction Cups rewards.
- **Commit # pending** Moved Oldale and Mint flags into unused persistent slots, preserved existing Oldale progress on Continue, and cleared hatch and evolution compiler warnings.

- **Commit # pending** Sun blocks new applications of Chill while preserving existing Chill effects.

- **Commit # pending** Corrected duplicate Sandstorm scoring for Sand Veil in singles and repaired AI battle fixtures and Tiana’s test party PP bonuses.

- **Commit # pending** Singles AI can anticipate player Tera and Mega Evolution when scoring attacks and choosing safe fast-KO switches. Available player Tera no longer grants automatic damage bonuses.

- **Commit # pending** Faster Rivalry users favor Entrainment when replacing an ability turns a projected loss into a win or safely shortens the fight.

- **Commit # pending** In singles, Fake Tears can compete on a safe tied finish and beats ordinary damage when the first drop saves a turn with time to spare.

- **Commit # pending** Singles Mud-Slap weighs lost damage against both KO timelines and favors a first accuracy drop that preserves the KO turn for opening leads with a teammate in reserve.

- **Commit # 0452e5c6cd** Tech and Pokémon Center tutor prompts initialize the move label and use the same buffer for expansion and display to prevent a runaway text copy.

- **Commit # 0452e5c6cd** Tech and Pokémon Center tutor lists use their own sprite IDs when selecting moves, avoiding access to unallocated Move Relearner state.

- **Commit # 0452e5c6cd** Tiana’s Tangela now has maximum PP for Rage as well as Synthesis.

- **Commit # 0452e5c6cd** Route 102 singles AI weighs defensive type changes, status choices, Rivalry and Lansat timing. Camouflage eligibility follows active terrain and Tera. Its defensive preview no longer treats Occa or other resist berries as lasting protection. Mud-Slap no longer crowds out first-use last-chance priority.

- **Commit # eef44390d6** Tiana’s Tangela has maxed Synthesis PP and coordinates Rage, Amnesia and recovery. Rest recognizes replaceable status. Smart Tera preserves inferred damage and ignores unassigned Tera types. Ability prediction handles all-zero weights.

- **Commit # eef44390d6** Restricted Mode tests reset badge and mode flags between cases and skip disabled species before reading Hidden Abilities. Acupressure checks explicitly target the user.

- **Commit # 01df9c7466** Wild Chansey always holds Lucky Punch or Lucky Egg. Corrected the Hidden Ability patch guard and aligned badge checks with the updated progression rules.

- **Commit # 01df9c7466** Restored the Restricted Mode trainer battle Bag ban and added badge gates for weather and terrain Ability Patches and a Moxie Mega Evolution restriction.

- **Commit # 01df9c7466** Aurelio stops offering his battle and berries after the Stone Badge in Restricted Mode.

- **Commit # 01df9c7466** The Pokédex shows Restricted Mode evolution levels only in that mode, including item evolutions.

- **Commit # 5b3c975c2b** Restricted Mode now blocks Box Link in Pokémon League Hall 4, which uses a separate layout from the other connecting halls.

- **Commit # pending** Fixed Finn's missing Union Room sprite by using Emerald's male Cooltrainer graphics.

- **Commit # pending** Fixed talking to the party follower dereferencing a missing map template and prevented Trainer Hill from treating it as an opponent.

- **Commit # pending** Added Hoenn's offline Union Room, Oldale's Galarian Zigzagoon trade and free Follow Me tutor. Fixed in-game trades using the trade ID as a party slot during the swap and nickname lookup.

- **Commit # pending** Fixed zero-damage attacks masking fast KOs and empty threat lists implying a KO at 1 HP. Smart switching checks critical damage against recovery and limits immunity switches to beneficial absorbers.

- **Commit # pending** Restricted the +6 last-chance priority bonus to the first attempt with a slower KO alternative.

- **Commit # 19cda216cf** Fixed untagged RNG calls matching empty function-test slots and isolated Pokédex tilemap cleanup between tests. Shortened TM77 Torment's description to fit the Bag and Shop.

- **Commit # pending** Medicine and Mega Stone gifts now play the item fanfare and return to the caller, so the Oldale clerk records the Potion as claimed.

- **Commit # b83d453e53** Unseen berry trees refresh changed assignments and invalid yields on map load. New games and refreshes use the same item-to-berry mapping.

- **Commit # 7a21e3e887** Added TM77 Torment to Oldale Ruins 1F, with six copies in Resource Mode.

- **Commit # pending** Added TM151 through TM170 and expanded the TM/HM pocket to 173 stacks. The new save layout invalidates previous saves.

| Change | Commit or status | Description |
| --- | --- | --- |
| Nuzlocke encounter audit | **Commit # pending** | Counts Birch’s Lab and the Trainer School separately from Littleroot Town and Rustboro City. |
| Torchic Tier Points | **Commit # pending** | Blaze starts at 3 points and reaches 1 at four badges. Speed Boost starts at 5 and reaches 1 at seven badges. |
| Exp. Candy prices | **Commit # pending** | Base prices give 1 through 5 EXP per Pokédollar from XS through XL. |
| Pokédex exit | **Commit # pending** | Skips the final sprite update after the close task frees the Pokédex view. |
| Littleroot Twin | **Commit # pending** | Talking to the Twin directs players to Birch’s lab without opening Route 101 before starter selection. |
| Pokédex Tier Points | **Commit # pending** | Select on Stats shows each ability’s cost from zero to eight badges. |
| Trainer School Bonsly egg | **Commit # pending** | Adds Bonsly to the standard egg roll and allows Mono Rock to receive it through the same one-time delivery handling as the other eggs. |
| Expansion 1.18.0 merge | **Commit # pending** | Migrates custom move effects and battle state to the shared resolver and retains Elastic held-item, party menu, and matchup commitment rules. Restores incoming Mega ability assignments and fixes Red Card permitting Z-Move reuse. |
| Summary Screen EV redistribution | **Commit # pending** | Accepts A or Start to save a valid spread and B to cancel. Shows unspent EVs or a stat cap when saving is blocked and refreshes the displayed Pokémon from the committed party data. |
| Oldale Ride Caller | **Commit # pending** | Changed the tile triggers for the ride caller so they're always above, and it now it happens while Oldale Var is still 0 (when navigating up to talk to the rival). |
| Chansey evolution and Egg Bomb | **Commit # pending** | Awards a Lucky Punch on evolution into Chansey with an empty held-item slot, locks it until badge eight in Restricted Mode, and adds a Restricted friendship evolution level floor of 60. Egg Bomb gains one critical-hit stage and a 50% chance to lower Defense. |
| Restricted Toxic Spikes | `9077a71ebd` | Consumes a layer on successful poison against an AI-controlled switch-in and announces the consumption. |
| Boxer’s Guard | `4e4ea300d7` | Replaces Hitmonchan’s Keen Eye with a Defense multiplier based on punching moves and Punching Glove. |
| Trainer-loss test isolation | `4e4ea300d7` | Restores shared battle state after testing ordinary, early-rival, and AI demonstration loss handling. |
| Snore and Bounce descriptions | `a79187ae17` | Restores the signature damage bonuses in the player-facing move descriptions using the wording from `04a9726ba9`. |
| AI scenario policy follow-up | `1c5410038d` | Adds conditional Archaludon Electro Shot and prospective Mega types to damage-only inference; revises fast-KO HP/Regenerator gates and replacement survival; applies observed-use Sucker Punch caution; clears stale active move history on switching while preserving party knowledge; corrects the Smart Trainer flag contract and adds focused regressions. |
| AI cache, damage-preview, and Elastic regression repairs | **Commit # pending** | Restores hidden-STAB damage during masked cache setup and clears inherited dynamic move type/category in damage previews. Repairs 64-bit flag fixtures, battler-ID and bit-field assertions, the weak-IV test include path, and stale map/species/Hidden Power fixtures. ROM build and all 568 Elastic tests pass. |
| Tech House secondary attacking IV expert | `ecb711f76f` | Completes party selection, configured species eligibility, confirmation, and single-IV maximization, including cancellation, Egg rejection, and already-maximized conditions. The selection screen shows Able/Unable using the shared eligibility check. Adds the description helper forward declaration required to compile the party screen. Registers the selector with `waitstate=1` so eligibility checks and dialogue wait for selection or cancellation. |
| Johanna TM reward quantity | `fb1d47f72b` | Awards six Lucky Chant TMs in every mode, relying on shared non-Resource TM quantity display handling. |
| Hidden Power tie selection | `6f319a0f09` | Randomly selects among equally valued best types at execution while keeping AI and Anticipation previews from consuming the selection roll. |
| Agent reference ownership | `08376dda45` | Moves AI behavior and change history into skill references and the Tier Points working audit into `analysis/`; preserves developer-owned prose while allowing focused technical documentation updates for requested code changes. |
| Damage-only STAB knowledge | `db9df93b11` | Keeps hidden STAB attacks available to damage, KO, and switch survival estimates without revealing specific move effects or populating active/party move history. |
| STAB inference restrictions | `3b01725fcc` | Excludes unrevealed self-recharge attacks and two-turn attacks without known charge-skip conditions through the shared STAB flag path while retaining revealed moves and explicit item omniscience in the Elastic knowledge profile. |
| General switch prediction suppressed | `58c29f391e` | Stops modeling player switches through ordinary AI switching logic while retaining move prediction and the restricted immunity-abuse path. |
| Trainer Tera eligibility repair | `58c29f391e` | Requires an explicit party Tera type even for Smart Tera trainers; generated and curated defaults no longer enable trainer Terastallization. |
| Damage-view transition repair | `625c9a436b` | Reveals Player Dmg and AI Dmg only after their table graphics finish transferring, preventing a flash of stale contents during entry. |
| Battle info return repair | `625c9a436b` | Moves enlarged AI damage graphics away from the options tilemap, preventing a blank screen when returning to the dropdown. Adds a VRAM layout regression. |
| AI and player damage displays | `625c9a436b` | Both show minimum normal–maximum critical damage (normal maximum when critical hits are blocked), collapsing `0-0` to `0`. AI Dmg keeps three ability columns with two-row headings and larger numbers where space permits. |
| Elastic test regression repairs | `afe3da6716` | Restores Drain Douse recovery targets, Float Stone handling and inference, repeatable Laser Focus, doubles Speed-drop coordination, and unspecified trainer Pokemon genders after the upstream upgrade. |
| Post-merge build repairs | `9208a1d5f9` | Restores ROM compilation and linking by migrating remaining battle-script commands, removing a duplicate trainer-script label, and updating enum handling. |
| Expansion 1.17.1 integration | `9e44808d30` | Resolves the upstream merge while retaining custom modes, trainer services and scaling, move effects, AI prediction, and move-service access on the updated APIs. |
| Two-trainer intro party trays | `089c029440` | Fixes overlapping Pokeball trays in paired battles, including Lola and Chandler on Route 109. Each trainer now has a separate visible row. |
| Proactive Color Change | `cb993f21b5` (2026-09-25) | Changes the target's type before immunity checks, including status moves; runtime eligibility and AI prediction share the rule. |
| Overwhelm Beam | `3c2264d738` (2026-09-27) | Adds a 120-power, 80%-accuracy Special Normal attack with an Insomnia ability-replacement secondary effect. |
| Round turn-tracking repair | `868293c1c6` (2026-10-04) | Prevents Round used on a previous turn from doubling damage on a later turn; adds singles and doubles regression coverage. |
| Custom test naming | `510e560dfe` (2026-10-04) | Renames the project test convention to `Elastic-tests: `. |
| Color Change animation coverage | `9cf5263470` (2026-10-04) | Adds animation expectations to Color Change tests. |
| Party-menu relearner repair | `766c31cb22` | Restores direct level-up move relearning from the party menu, with Resource Mode costs and facility restrictions. |
| Party-menu relearner regression coverage | `766c31cb22` | Adds nine regression cases covering availability, selected Pokemon, service costs, and crowded party menus. |
| Unown form IVs | `bcd861114b` | Gives randomly generated Unown three form-dependent perfect IVs, covering fixed triples, one-fixed-stat forms, and punctuation-form selection rules. |
| Adaptive Hidden Power | `bcd861114b` | Makes Hidden Power a 60-power Unown-only move with a damage bonus based on Attack relative to Special Attack. It chooses its type after switching using revealed ability information and known modifiers, and announces the type before Proactive Color Change. |
| Compact party-options box | `1c6f8598b6` | Restores the compact party-options box and shortens the move relearner label to `RELEARN`. |
| Documentation organization | `766c31cb22` | Separates current feature descriptions, change history, and developer maintenance notes. |

These entries record patch contents, not a new test run. The newest commit boundary does not extend the September full-history gameplay audit.

## Modes, progression, and party limits

| Feature | Implementation commits |
| --- | --- |
| Mode selection and startup configuration | `42c5eeeb3d`; Resource/EV startup integration `afe367d583`; level-cap integration `deb19c05ef` |
| Resource Mode: finite TMs, consumable costs, and berry rules | `a9a46378a0`, `16ee6c0fd7`; held-item persistence and wild-consumable transfer repair `0799104ebb` |
| EV Mode and progression-based EV caps | `ffc1ad361b`, `ac1003e4b3`; cap/enforcement restoration `67fd498d45` |
| Restricted Mode battle-item limits and evolution restrictions | Bag-item restriction `51997a50c6`; evolution-move guards `6b6d39460d`; item-evolution guards `bfd34cd4c7`; evolution repair `0c5750859b` |
| Restricted Mode automatic held-item clause | Early implementation `561746c192`; automatic enforcement `ceca765303` |
| Restricted Mode ability and setup limits | Ability Patch guard `5cfb964e71`; Moxie/Defiant/Mirror Herb guards `5bf4ab34f8`; Gorilla Tactics suppresses player Choice Band/Scarf effects `f70470b888` |
| Tiered party budget and display | Display/Tera guards `25cb571c14`; 4–6 point entries `539550a306`; startup integration `eaa0e78e0e` |
| Tier Point enforcement across PC moves, capture, gifts, evolution, and hatching | `d60c8d11e3`, `6eb74a17e9`, `2c1866bd1a`, `f77b3b0562`, `d82ecd712c`, `31521844e7` |
| Ability-aware Tier Points and ability-swap restrictions | `90b834a506`, `f8d55383b9` |
| MaxTierPoints across evolution chains, teaching eligibility, and Mega endpoints | `eb69f0ece0`, `985efb9d37`; source/document consistency `11c627aca2` |
| Progression-scaled split EXP | `b52d7017aa` |
| Strict level caps and scripted level increases | Strict caps `9f05dad927`; additional level-up handling `74890d32a6`; auto-evolution and EXP Candy cap repair `96612a0097` |

## Monotype, encounters, and Terastalization

| Feature | Implementation commits |
| --- | --- |
| Monotype wild encounters and tree encounters | `d3ac7d1908`, `b7dda88681`, `108f3c6b94` |
| Monotype exceptions, evolutions, and split-evolution gender control | `e94b415385`, `fe98227f6f`; Shedinja/type lookup `1d8a0a1b29` |
| Monotype starter/gift options and three-perfect-IV gifts | `62e2a2f856`, `90196177b1`, `c903cefea8`; gift IV fix `1b308fbbbd` |
| Monotype catch-rate floor and fishing guards | `36a4a57e53`, `89eeeb0191`, `17ae9e7921` |
| Monotype startup resist berries | `a3c602a181` |
| Random and curated Tera assignment | `427014b1c5`; main curated pass `e39d21c6d4`; separate distribution data `0d9ccc314a`; fallback refinement `eb69f0ece0` |
| Player Tera, Tera Orb acquisition, and Restricted Tera eligibility | `7fdbe2f144`, `6681292cda`, `74b1d125c6`, `650ed69d0b`, `25cb571c14` |
| Sweet Scent double-encounter chance | `8e5f359474`; state-handling fix `6832160cef` |

## Move services, items, and quality of life

| Feature | Implementation commits |
| --- | --- |
| Menu Move Relearner and Resource Mode costs | `86df472e63`; low-point exception `0c63a31be8` |
| Pokémon Center Tutor | `c8e97f7aea`, `af68b16bc0`, `27b7e29de2`; known-move exclusion `2abeb845d3`; low-point exception `07e26dbde6` |
| Tech House/Tech Tutor and niche-ability tutor | `06038813a6`, `2e29a8037f`, `f23f6aae7e`; two-option/species-specific ability tutor `fcc52a8afa` |
| Dynamic tutor/relearner point awards and later-badge tutor data | `6657c02dbb`, `9e4907f57c`; Beedrill/species exception adjustment `6a75115a04` |
| Mode-dependent TM quantities and HM-to-TM migration | `aa9e68e067`, `4bc8395b06`, `e61b1710a5` |
| Plain, regular, and Gold Bottle Cap services | `0d34f8c366`, `75715dfc19` |
| MenuFly, custom Cut users, and deletable HMs | `3687e49fe5`, `788df3d315`, `cfa37ccd61`, `56d74513dd`; Fly approach triggers `f22ed33b03`; Route 109/Briney failsafe `df7364a608` |
| Pokédex Plus, party nicknames, and Box Link | `aed58485c6`, `9fc23521eb`, `c1e8fd5840`; naming adapted to Expansion `2f4cae0bac` |
| Fake RTC and in-game time advancement | `f92d4c13dd` |
| Reduced egg steps, hatch auto-boxing, and hatch memo | `8109fb58de`, `f77b3b0562` |
| Larger bags and minimum berry yields | `b78bcfe55f` (save-breaking change), `b1569e4087`; later individual berry overrides remain in source |
| Summary IV/EV display and EV redistribution | `0ce0e855df`, `532d14cf37`, `2f4cae0bac` |
| Triumph participation counts and Pokémon Details page | `d81fe4a78a`; restoration/display `6caaf26c77`; Details layout `985efb9d37` |
| Trainer-class pre-battle healing and post-battle sleep rerolls | `8ee8b797ed`, `25abb4daf7` |
| Trainer prize money based on total opposing levels | `c9a5ff44fc`; later restoration included in `085910e20f` |
| Suction Cups fishing rewards and lenient fishing timing | `3e08a521e2`, `17ae9e7921`, `e7bdc4146e`; reward restoration `5d34747fa5` |

## Custom moves and abilities

| Feature | Implementation commits |
| --- | --- |
| Mud Sport/Water Sport protection and AI support | `9b7f7206c0`, `9fe2bc8d56`, `8dc19a1451`, `8911bb3be4` |
| Proactive Color Change, including AI type prediction | `cb993f21b5` |
| Overwhelm Beam: damaging Normal beam with an Insomnia secondary effect | `3c2264d738` |
| Round power boost confined to the current turn | Repair `868293c1c6` |
| Drain Douse | `432b00e197`; loop fix `fe64fecd8f`; move-end absorption rework `f3744907b1`; test/API repair `be3390bd51` |
| Chilling Water bonus for Ice-type users | `67fd498d45` |
| Hail with Snow's Defense boost; affection mechanics removed | `572b2f744f`, `aff25e61b6` |
| Big Root's 40% recovery bonus restored | `b21e72f566` |
| Metal Rush and weight-dependent rider | `c7ee8ad345`, `c5b8784b92`; restoration `fc02d3e737` |
| Improved Stockpile/Swallow and Gluttony synergy | `c3e648e71c`; repairs `8bd215017a`, `9febfb4eb7` |
| Custom Present distribution and Echoed Voice | `dcfdbdf3a6`, `83efbbf34e`, `d2cc2a8bf2` |
| Refresh cures all major statuses; Razor Wind responds to Tailwind | `6fc7851af8`, `ef524ca30f`; runtime restoration `d92f4c0db6` |
| Life Dew singles healing and accuracy-raising Foresight/Odor Sleuth/Laser Focus | `124a4aba4d`, `743e380045`; restoration `085910e20f` |
| Electro Ball/Punishment, Assurance, and species-specific Snore/Bounce changes | `605b212073`, `cbcc6fa700`, `dde6ecbad8` |
| Befuddle, Perplex Dance, and Cut's Grass-target critical bonus | `02b670576c`, `04e8acf271`, `ec25d70aa6` |
| Big Pecks defensive protection and Heavy/Light Metal bounds | `193f287ec2`, `5a7ff5cecb`, `52dcad264b` |
| Honey Gather/Honey rework | `87063ef5b8`; regression repair `23421cb46e` |
| Cute Charm, Frisk, and Illuminate move-category interactions | `8873931270`, `ece86112ff`, `35af2b0ad0`, `d1d3622877`, `51107271f3` |
| Fur Layer/Covered and Solar Core | `751228c71d`, `366e2b0244`, `1460453826` |
| Limber, Truant, Water Veil/Aqua Ring, and Inner Focus/Focus Punch buffs | `7519f785d7`, `aa0fa146fe`, `eecd6f492f`, `892128d5e6`, `5b8a8c64a7` |
| Damp moisture healing | `3a3b1f5373`, `b2b4ebef95`; associated AI `8911bb3be4` |
| Merry and Dedicated | `78fdff7719`, `02d1efbfb3` |
| Astral Charge, Anticipation, and Forewarn | `9fcc4a7c21`, `9129bf865f`, `a9811e3e50`, `1f6633f157` |
| Mystic/Dominate and additional burn-penalty exceptions | Derived abilities `007c0519bb`; Hyper Cutter/Flare Boost exceptions `06ed994876`; restoration `9febfb4eb7` |
| Lucky Chant/Safeguard late-action duration | `04a9726ba9`, `e901c9c6b8`, `5875900b61` |

## Battle AI

The [AI summary](../../modify-elastic-emerald-ai-logic/references/behavior-summary.md) expands these entries into per-move rules, knowledge limits, and simulation contracts. “AI” here means the game's battle decision code.

| Feature | Implementation commits |
| --- | --- |
| Hidden STAB inference and non-protecting move knowledge | `59b76d3fcd`, `4bb634c651`; merge repair `829ec9c367`; switching integration `7ee8501957` |
| Smart-trainer policy and repeated-switch immunity prediction | `72a47e0272`, `2a278a5a56`; flags restored `86a1b336ef`; simplification `9335949404` |
| Revealed item history and deliberate full player-item knowledge | `ac7f19cbd6`, `3c07dac5ed`, `6cf60d5e69` |
| Move-effect viability before damage ranking, including residual/binding value | `7a57d6931d`, `d15ae7979e`, `cf246c99c5`, `41dd243ec6` |
| Doubles target coordination and damage optimization | `8d8f319d02`, `a27a48156d`, `7dfb075b05`; restoration `934f83278c` |
| Status, recovery, screens, and setup scoring | `93531a3cea`, `6e5f7576f7`, `50a6b64898`, `9b1bdd30a6`, `08b7585ba5`, `f3fb33af5a` |
| Speed-control thresholds and doubles coordination | `c098ddca1c`, `321ef0e57c` |
| Coaching and reversible stat-change simulation | `4a52d27b94`, `0d40937518`, `a0437698e7`, `0abf70faf9` |
| Defensive Tera simulation and player-Tera information limits | `bd8658f64c`, `10f438d2f0`, `7829b03a9c` |
| Current fast-KO switching with matchup commitment | `53239d220d`; no-effect/pivot handling `9c4b986496`; established commitment reset on player switch `c753e34660` |
| Battle information and damage-debug views | `dea75e5c6d`, `dc794373b3`, `3ee4fe2a78`, `995fbe355c`; runtime debug gate restored `124606eb8c` |

## Maps, trainers, and progression content

| Feature | Implementation commits |
| --- | --- |
| Poryscript foundation and Petalburg Forest route boss Aurelio | `e334707a51`, `3b82402048`; trainer restoration `dcd0380d63` |
| Oldale Ruins, Petalburg Grove, Sandfront, and Rustboro Grass | `04b55fbe93`, `296aa67297`, `d54392a974`, `f8983d2fa6`, `5dcdf0d0e6` |
| Trainer School demonstration, party preservation, egg service, and no-whiteout battles | `941fbf0a7a`, `6a16652bcf`, `4f34de84da`, `753535f4d7`; player-side AI battle backsprites `2c07078933` |
| Dewford Garden, Granite Cave trainers/items, Brawly, and Steven/Tera Orb | `6ebe9e4727`, `7ba108e51d`, `b0d0411d10`, `02a4e753c6`, `74b1d125c6` |
| Dewford Delibird, Good Rod, and Rustboro trade Monotype gate | `1b308fbbbd`, `22104fc029`, `0d3bdfec64` |
| Cindy progression rematches | `ed8ec1d021`; badge-query fix `75cd496b13` |
| Petalburg Grove Birch scene and second-badge cleanup | `b565b3eb80`, `2521e0ed74` |
| Route 109 boss Cassia, beach trainers, and Edmond's doubles reward | `619a0447de`, `01a1b06c9a`, `ec25d70aa6`, `591b03388a` |
| Mirage Island portal, dedicated map section, and legendary rolls | `7fc131b6ed`; BST threshold adjustment `686c22eab6` |
| Flannery's non-terrain fog | `48bf87b52a` |

## Developer tools and restoration milestones

| Change | Commits |
| --- | --- |
| Trainer documentation synchronized from marked party sections | `f1c9171da6` |
| Trainer-set diversity analysis | `9deecbc424` |
| Source-backed encounter and item-acquisition documentation automation | `5251c8f9ee`; item-rendering refinement `483b1ef9ac` |
| Learnset and move-analysis tools | `7f09ab2b83`, `8a558241f7`, `017a1b8384`; off-type analysis `6657c02dbb` |
| Defensive typing/STAB wall rankings | `80004d3f08` |
| Unconventional first-stage level-1 move analysis | `9c12ae6d16` |
| Post-upgrade player palette and HP-bar color fixes | `38bad90219` |
| Historical feature restorations and regression coverage | `d92f4c0db6`, `0c5750859b`, `3cbf01e171`, `9febfb4eb7`, `085910e20f`; final fixture/commitment corrections `9c4b986496`, `c753e34660` |

## Reworked approaches

- Clean-state/literal-lead fast-KO switching (`6f1d67a6f4`, `8d856e4bcf`, `4547aff533`) was removed in `5440fb44b4` in favor of weather-setter preservation. Matchup commitment (`53239d220d`) later replaced that separate preservation path.
- Fishing briefly prevented fish from escaping (`bd0ec22dae`). The later design (`e7bdc4146e`) restored failure while making timing more lenient.
- The standalone host-driven AI-versus-AI simulator began in `9ebc494153` and was removed in `9c4b986496`. The in-game AI-versus-AI battle mode remains separate and supported.
- PC access through the Pokénav (`4a17ce7633`) was replaced by Box Link (`c1e8fd5840`).

- `9f4fc64309`: aligned machines with the 79-move plan (76 TMs and Cut/Flash/Rock Smash HMs); retired machine rewards use Tera Blast pending final placement.

- Commit # pending: restored all 25 retained TM numbers from before `9f4fc64309`; new moves replace retired slots before extending the list. Tera Blast remains the placeholder reward.

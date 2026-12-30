# Elastic Emerald damage calculator

Run from the repository root with Node.js 22 or later, npm and GNU `cpp` on PATH.

```sh
cd tools/calc
npm ci --ignore-scripts
npm start
```

Open http://127.0.0.1:8080/ locally. Set `PORT` to change the port.
Restart the server and refresh the tab after editing game data. Only dependency
changes require another install. No ROM or Showdown checkout is needed.

## Using the calculator

**Elastic** replaces S/V in the generation selector and is the default on the
main page. Older generations and Champions use their original data.
Search by trainer ID with spaces in place of underscores, for example
`ROXANNE 1`. Elastic presets include a party slot number. Mass comparisons
have an Elastic tier. Smogon presets, blank sets and imported teams still work.
Imports use browser storage for this origin. The main page works offline after
installation. Mass comparisons use CDN libraries and Random Battles downloads
sets from data.pkmn.cc.

## What the calculator models

Trainer sets come from `src/data/trainers.party`. The calculator uses authored
levels, IVs, EVs, natures, held items and explicit moves. When a set omits all
moves, it uses the active level-up table at that level. An omitted ability
defaults to the first listed ability. Check the actual encounter for random
abilities, level scaling, evolution, mode-specific substitutions and story flags.
Selecting a trainer does not set the battle format or activate Tera.

Use the checkboxes on the affected Pokémon's panel for battle state.

| Control | When to enable it |
| --- | --- |
| Cheer | Another living party member has used Cheer. |
| Chill | Cold Snap has chilled this attacker. |
| Douse | This attacker has received Drain Douse. |
| Anticipation | The defender’s Anticipation has triggered and is reducing super-effective damage. |
| Merry | This Pokémon has activated Merry with a gifting move. |

Clear those controls when the situation changes. The calculation uses all four
move slots and the held item for Boxer's Guard. It also handles Mystic, Solar
Core, Dominate, proactive Color Change on attacks, Big Pecks, the Hyper Cutter
and Flare Boost burn exceptions, Punching Glove, Big Root, and the species or
typing bonuses for Snore, Bounce and Chilling Water. Electro Ball interpolates
between Speed ratios, and Punishment ignores Defense stages unless Big Pecks
protects them.

Select plain Hidden Power for automatic Unown type selection. The calculator
uses entered abilities and items as known information, shows ties in the
description and uses the first tied result. A named type such as Hidden Power
Ice forces that type for inspection. The game can choose randomly among ties
and uses revealed information. Color Change and incomplete knowledge can
therefore produce different results.

The app estimates a single attack. Use the stage and field controls for
changes from earlier actions. It does not resolve status moves, subsequent
ability triggers, AI decisions, full residual turns or legality. Unmodeled
effects and the type chart use Smogon Gen 9 rules. Verify survival guarantees
against the game source.

## Maintaining the integration

- `upstream/` contains the unmodified MIT-licensed `src/` and `LICENSE` from
  [smogon/damage-calc at ea00d90](https://github.com/smogon/damage-calc/tree/ea00d90f1eef3c0d9a5d0e32d9f422404a5b6626).
  To update, replace these files from a matching upstream revision and pin
  its corresponding published `@smogon/calc` version in npm.
- `data.js` preprocesses the game headers using the checkout's configuration
  and matches constant names to Smogon IDs. No generated game data is tracked.
- `server.js` assembles the upstream wrapper, disables analytics and serves
  local assets on loopback. It follows upstream's browser module preparation
  and merges Elastic records before the engine builds its ID indexes. Check
  those insertion points against the upstream build script on upgrades.
- `trainers.js` resolves trainer presets. `mechanics.js` adapts the pinned
  browser scripts at their damage calculation stages. The adapter checks each
  insertion point at startup. Keep changes outside the vendored files.
- Run `npm test` in this directory for calculator-only checks. These load the
  browser engine scripts with source data. They do not run the game engine.
- After an upgrade, compare the displayed stats and move power with the game
  headers, check the selected damage roll, import and export a set, and verify
  that changing generations leaves the upstream records intact.

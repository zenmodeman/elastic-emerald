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
main page. Older generations and Champions use their original data. Select a
blank set or a Smogon preset on each side, edit the four moves, or import a
Showdown team. Imported sets are saved in browser storage for this origin.
The main calculator runs offline after installation. Upstream mass comparisons
use CDN libraries and Random Battles fetches sets from data.pkmn.cc.

The Elastic overlay reads species stats, weights, types, abilities and move
power, type and category from this checkout. It includes status moves for
set editing. The ability menu still allows arbitrary choices. Presets are
Smogon sets, not Elastic trainer parties. The app does not check game legality.

Smogon's Gen 9 rules still determine damage, move flags, hit counts, variable
power, item and ability effects, and the type chart. A matching name does not
guarantee matching mechanics. Custom moves can use basic power without their
special effects. Unmatched forms may lack metadata such as evolution status.
Use the game source to verify survival guarantees.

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
- After an upgrade, compare the displayed stats and move power with the game
  headers, check the selected damage roll, import and export a set, and verify
  that changing generations leaves the upstream records intact.

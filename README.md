# Summoner's Grimoire – Expanded Summoning

**Fable Anniversary · Windows · v0.12**

Keep the summons you earn and choose which one answers your next cast. When your summon kills an eligible enemy, that form joins your collection without replacing your favorite. Each save remembers its own unlocks and selection.

[Download Summoner's Grimoire 0.12 for Windows](https://github.com/AnlionGamer/Fable-Anniversary-SummonersGrimoire-ExpandedSummoning/raw/refs/heads/main/downloads/SummonersGrimoire-0.12.zip)

## Requirements

- **Fable Anniversary on Steam, build 867695**, using the standard Windows executable. The mod checks the executable against a specific build. Normal difficulty was used for the creature audit.
- **[Fable Anniversary Configurator 1.0](https://www.nexusmods.com/fableanniversary/mods/105)** for its specific `d3d9.dll` mod loader. Install it separately. If you already have a different `d3d9.dll`, check compatibility before replacing it.
- **The Summon spell** learned in game. You can continue an existing character. A controller is optional.

You do not need the Modded Game launch option, a compiler, or any creature data files from this repository. The optional backup tool uses Windows PowerShell.

## Install or upgrade

1. Close Fable. Extract the download outside the game and save folders.
2. **Back up your saves.** Run `Backup_Fable_Saves.bat` and look for the verified file count and ZIP path, or copy your entire `Documents\My Games\FableHD\Saves` folder somewhere safe.
3. Install Configurator as directed by its author. Its `d3d9.dll` belongs beside `Fable Anniversary.exe` in `Fable Anniversary\Binaries\Win32`.
4. **Upgrading from Summon Collection?** Remove `SummonCollection.dll` from `DLLMods` first. Never load both versions together. Leave your saves intact. The embedded collection format from 0.6 onward is unchanged.
5. Copy `SummonersGrimoire.dll` from the ZIP's `DLLMods` folder to `Fable Anniversary\Binaries\Win32\DLLMods\`.
6. Launch the game normally. With Summon learned, open the grimoire, equip a form, then cast Summon. Save your game to keep the change.

## Controls

| Action | Keyboard | Xbox controller |
| --- | --- | --- |
| Open or close | F7 | Click both sticks together |
| Choose a group | Up / Down or W / S | D-pad up / down |
| Browse variants | Left / Right or A / D | D-pad left / right |
| Equip | Enter | A |
| Cancel | Esc | B |

Groups with the highest unlocked summon rank appear first. Stronger variants sit on the left. Choosing a form takes effect on your next cast. Recasting the same live summon attempts to refresh its timer.

### Reading the names

Version 0.12 matches creature records to the Anniversary guide where the evidence is strong. For example, the second Bandit Leader tier matches **Twinblade Bandit Lieutenant**. The starting summon stays **Wasp**. Some variants share a name. Use the position beside Rank to tell them apart. See the [name research](Names.md) for sources, uncertain cases and the full comparison.

Upgrading from 0.10 or 0.11? Close the game and replace only `DLLMods/SummonersGrimoire.dll`. Your unlocks and selected variant stay the same.

## Saves and troubleshooting

An older unmodified save starts with the Wasp and its current eligible summon. Earlier kills cannot be recovered reliably. Reloading restores only the progress recorded at the time of that save.

If F7 does nothing, check `DLLMods\SummonersGrimoire.log`. A build mismatch means the game executable or loader is unsupported. If no log appears, check the loader and folder locations. The reference loader's SHA-256 is `e94c27ca106db1a4d72a70e4c096f6495ff64b2e852c080e9030e992b95c778a`.

To uninstall, close Fable and remove `SummonersGrimoire.dll`. Saving without it may erase collection data. If a save fails to load, move the affected Saves folder aside and restore your clean backup into an empty Saves folder.

**Testing status** — Offline checks covered seven save headers and simulated menu, capture and recast behavior. The backup tool checks every file by size and SHA-256 before publishing a ZIP. Its PowerShell code was tested on Linux with both ZIP path styles and damaged copies. The Windows batch launcher, new labels, live recast timing and removal with existing saves still need Windows verification.

## Source and audit

See [technical notes](Notes.txt), [ranking and eligibility audit](Audit.txt), [creature records](CreatureAudit.csv) and [summon names](SummonNames.tsv). Eligibility alone does not guarantee a creature appears in a playable encounter.

Build and test from the repository root on Linux x86-64 with GCC, GNU binutils supporting i386pe, and Python 3.

```sh
sh src/build.sh
gcc -O2 src/test.c -o test && ./test
python3 src/offline.py
```

The build produces `DLLMods/SummonersGrimoire.dll`. The MIT license covers this project. The game and Configurator are distributed separately.

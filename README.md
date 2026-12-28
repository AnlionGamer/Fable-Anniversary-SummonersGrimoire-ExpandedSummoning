# Summoner's Grimoire – Expanded Summoning for Fable Anniversary

**Choose which creature answers your Summon spell.** Summoner’s Grimoire is a free, open-source Fable Anniversary mod for Windows. When your summon kills an eligible enemy, that creature joins your collection, even if it’s weaker. You keep your current summon until you choose another.

**[Download v0.15 for Windows (ZIP)](https://raw.githubusercontent.com/AnlionGamer/Fable-Anniversary-SummonersGrimoire-ExpandedSummoning/refs/heads/main/downloads/SummonersGrimoire-0.15.zip)** · [Installation](#install-or-upgrade) · [Controls](#controls) · [Report a bug](https://github.com/AnlionGamer/Fable-Anniversary-SummonersGrimoire-ExpandedSummoning/issues)

## How to choose your summon

1. During gameplay, press **F7** or click **both controller sticks** together. The game pauses while you browse.
2. Pick a group, then move left or right to browse variants. The strongest unlocked groups appear first, with stronger variants on the left.
3. Press **Enter** or **A** to equip. Cast Summon to switch immediately, even while another summon is active. Recasting the same creature refreshes its timer.

**No new game required.** Each save keeps its own collection. On an existing unmodified save, you start with the Wasp and your current eligible summon. You’ll need to earn previously replaced forms again.

## What changed in v0.15

- The Grimoire checks whether you control your Hero before opening. If you hold the shortcut through a loading screen or conversation, release it and press again once control returns.
- Press **Tab** or **Y** inside the Grimoire to change the keyboard or controller shortcut. Your settings apply across Heroes.
- Upgrading from v0.14? Close Fable and replace only `DLLMods/SummonersGrimoire.dll`. Your save format stays the same.

## Requirements

- **Fable Anniversary on Steam, build 867695**, using the standard Windows executable. The mod checks the executable against a specific build. Normal difficulty was used for the creature audit.
- **[Fable Anniversary Configurator 1.0](https://www.nexusmods.com/fableanniversary/mods/105)** for its specific `d3d9.dll` mod loader. Install it separately. If you already have a different `d3d9.dll`, check compatibility before replacing it.
- **The Summon spell** learned in game. You can continue an existing character. A controller is optional.

You do not need the Modded Game launch option, a compiler, or any creature data files from this repository.

## Install or upgrade

1. Close Fable. Extract the download outside the game and save folders.
2. **Back up your saves.** Copy your entire `Documents\My Games\FableHD\Saves` folder somewhere safe.
3. Install Configurator as directed by its author. Its `d3d9.dll` belongs beside `Fable Anniversary.exe` in `Fable Anniversary\Binaries\Win32`.
4. **Upgrading from Summon Collection?** Remove `SummonCollection.dll` from `DLLMods` first. Never load both versions together. Leave your saves intact. The embedded collection format from 0.6 onward is unchanged.
5. Copy `SummonersGrimoire.dll` from the ZIP's `DLLMods` folder to `Fable Anniversary\Binaries\Win32\DLLMods\`.
6. Launch the game normally. With Summon learned, open the grimoire, equip a form, then cast Summon. Save your game to keep the change.

## Controls

| Action | Keyboard | Xbox controller |
| --- | --- | --- |
| Open or close | F7 | Click both sticks together |
| Controls inside the book | Tab | Y |
| Choose a group | Up / Down or W / S | D-pad up / down |
| Browse variants | Left / Right or A / D | D-pad left / right |
| Equip | Enter | A |
| Cancel | Esc | B |

To change a shortcut, open Controls, select Keyboard or Controller with Enter or A, press the shortcut and release it. Check the preview and confirm with Enter or A. Esc or B cancels. Restore defaults resets both after confirmation.

- Keyboard accepts F2 through F12, digits or letters except WASD. Optional modifiers are Ctrl, Shift and Alt. Alt+P and Alt+F4 are reserved.
- Controller accepts L3, R3, LB, RB and X, alone or in pairs on the first connected controller. Choose a pair to reduce conflicts. A single button may already have a game action.
- The mod saves confirmed settings to DLLMods/SummonersGrimoire.ini across Heroes. To recover the defaults, close Fable and remove only that INI.
- Release the shortcut after travel or dialogue and press it again when you regain control. If the book stays closed during ordinary play, check DLLMods/SummonersGrimoire.log immediately after the attempt.

See [Creature names](Names.md) for the sources behind the menu labels.

## Saves and troubleshooting

Reloading restores only the progress recorded at the time of that save.

If your shortcut does nothing, check `DLLMods\SummonersGrimoire.log`. A build mismatch means the game executable or loader is unsupported. If no log appears, check the loader and folder locations. The reference loader's SHA-256 is `e94c27ca106db1a4d72a70e4c096f6495ff64b2e852c080e9030e992b95c778a`.

To uninstall, close Fable and remove `SummonersGrimoire.dll`. Saving without it may erase collection data. If a save fails to load, move the affected Saves folder aside and restore your clean backup into an empty Saves folder.

The startup log identifies the DLL as `0.15 private candidate`. This release uses the same DLL tested on Windows.

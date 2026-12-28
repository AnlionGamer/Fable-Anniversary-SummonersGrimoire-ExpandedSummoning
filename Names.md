# How the grimoire identifies summons

[All 130 records and their evidence](NameEvidence.tsv) · [Original identifiers, groups and ranks](SummonNames.tsv)

These are English menu labels for the normal difficulty data described in [the audit](Audit.txt). The available files include internal identifiers and gameplay definitions. They do not include a complete English localization table linking every variant to a HUD string. A guide match is evidence of the name players encounter, not proof that the game displays that exact text.

## What changed in 0.12

- **Bandits.** The ordinary and Twinblade lieutenants have different health, rewards and weapons. Record 1156 matches the Twinblade entry across all four checks. Its guard and villager counterparts share that profile. The third tier has different values, so it keeps Bandit Leader III. A weapon in parentheses describes the definition, not a new class. The entry for Murder With a Twist uses the quest title.
- **Balverines.** Record 1228 has White Balverine references for its brain, attack style and hit location. Record 1229 has a Northern Wastes hit location and matches the Frost Balverine profile. The easy variant has no supported separate title, so it shares Balverine. Monster Guard shares some White Balverine components but has its own brain and different rewards. Its previous label stays.
- **Undead.** Both Ice Horde records match Wraith in the field guide and the frozen undead in the Northern Foothills walkthrough. The weapon identifier says sword while the guide describes a mace, so the menu does not promise a weapon. The basic sword and axe soldiers match Undead Minion. The guide alternates between Chieftain and Lieutenant. The game uses Lieutenant for the weapons and attack style, and the summon achievement guide agrees.
- **Insects.** The picnic, second and third wasp forms match the green, black and red profiles respectively. The starter has a separate definition with no experience or renown reward. The other first-tier wasp differs in health. Neither gets a guessed color. Beetle names only affect previously unlocked records.
- **Variants.** Weapon descriptions replace arbitrary letters where the game identifies the weapon. When several records have the same supported name, the menu position distinguishes them. Sharing a label does not merge saves, ranks, unlocks or choices. Remaining level numbers and letters are menu distinctions. Retained entries are unchanged from 0.11 and do not imply an independently verified title.

## Evidence and limits

The comparison uses the original normal-mode names.bin and the game.bin described in Audit.txt. Health is an estimate for comparison with the guide, not a live measurement of summoned health. The matching profiles use the creature float following bytes 86 87 B4 78 multiplied by ten, and the integer fields following 4A 68 38 26 and 57 DE 7E 27 in CCreatureDef. The latter two track experience and renown across the guide. There are exceptions. No name was inferred from summon rank alone.

The weapon, attack style and brain columns resolve the object indices following E8 59 0F BA, 23 03 84 B2 and 6F 56 AB B8. The hit location comes from the first entry in CHitLocationsDef. Equipment references can include fallback weapons. They do not guarantee what the summoned actor will equip.

## References

- [Prima Games, Fable Anniversary, Creatures](https://primagames.com/eguides/fable-anniversary-eguide/enemies-a-field-guide-for-the-fearless-and-foolhardy/creatures)
- [Prima Games, Challenge Achievements](https://primagames.com/eguides/fable-anniversary-eguide/quick-reference/achievements-and-avatar-awards/challenge-achievements)
- [Prima Games, Northern Foothills](https://primagames.com/eguides/fable-anniversary-eguide/walkthrough/the-heroes-guild-to-archons-folly/northern-foothills)
- [Prima Games, Twinblade's Tent](https://primagames.com/eguides/fable-anniversary-eguide/walkthrough/darkwood-to-twinblades-camp/twinblades-tent)

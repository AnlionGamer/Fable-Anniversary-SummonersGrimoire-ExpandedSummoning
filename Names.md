# How the grimoire identifies summons

[All 130 records and their evidence](NameEvidence.tsv) · [Original identifiers, groups and ranks](SummonNames.tsv)

These are English menu labels for the normal difficulty data described in [the audit](Audit.txt). The available files include internal identifiers and gameplay definitions. They do not include a complete English localization table linking every variant to a HUD string. A guide match is evidence of the name players encounter, not proof that the game displays that exact text.

## Model review in 0.14

We inspected 48 cooked packages from a Windows installation. The evidence table lists possible package stems for each record. These associations are inferred from internal identifiers, common references and the available models. The original asset lookup table was unavailable. An individual outfit, equipped weapon or localized HUD name cannot be guaranteed from a package alone.

- **Green Wasp** (1283) matches HORNET_01. Its main mesh uses Thingy_Skin_01_24_d, which appears green and yellow. The other two wasps use skin 03 and distinct Prince body textures respectively. Their red and dark blue appearances agree with gameplay. The picnic and starter records keep their existing labels.
- **Wraith (Chains)** (1279) matches NW_ICE_HORDE_02. It adds a 218-triangle section with a chain material and texture. NW_ICE_HORDE_01 (1278) has no such section. This qualifier describes a model difference, not a new enemy class or strength tier.
- **Other models.** The regular, White and Frost Balverines have distinct body textures. Scorpion colors agree with the records. The basic beetle has a dark body despite a texture name mentioning green. No color is assigned to that record.
- **Unresolved appearances.** Bandits use interchangeable parts. Neither the Monster Guard nor the three rival heroes have a proven individual model assignment. The two possible rival apprentice packages do not establish alignment. The mesh review used embedded low-resolution textures without live shaders or the shared texture caches.

## Appearance review in 0.13

The guide's order of colors conflicts with the creatures a player actually summoned. We used the observed color for each menu choice. Black is the guide term for the darker wasp, which looks blue in play. This changes only the displayed labels.

| ID | Summon rank | Previous label | Current label | Reason |
| --- | --- | --- | --- | --- |
| 1287 | 4 | Red Wasp | Black Wasp | Observed dark blue |
| 1286 | 3 | Black Wasp | Red Wasp | Observed red |
| 1284 | 1 | Green Wasp | Picnic Wasp | The record identifies the picnic encounter, with no color |
| 1297 | 0 | Black Beetle | Guild Stag Beetle | Guild record |
| 1298 | 0 | Black Beetle | Stag Beetle | Generic record |
| 1299 | 0 | Red Beetle | Stag Beetle Queen | Queen record and attack style |

All 130 identifiers, equipment references, attack styles, hit locations, brains and comparison values were rechecked against the local database. The evidence table distinguishes player observations, guide inferences and descriptions drawn from records. The candidate visual reference is the 32-bit value eight bytes after the start of the C8 63 6B 2E marker in the creature record. It groups related models but does not uniquely identify a complete outfit. It cannot establish a texture color. For example, 1283–1285 share value 3888, while 1286 and 1287 use 3889 and 3890. Both latter records share appearance component 9222.

Black and Brown Scorpion are explicit in their identifiers. White Balverine has three supporting references. Frost Balverine and the Twinblade profiles still rely partly on guide comparisons. The weapon descriptions reflect equipment references and can differ from visible gear. The records do not settle these questions, so those names stay unchanged pending stronger evidence.

## Other naming decisions

- **Bandits.** The ordinary and Twinblade lieutenants have different health, rewards and weapons. Record 1156 matches the Twinblade entry across all four checks. Its guard and villager counterparts share that profile. The third tier has different values, so it keeps Bandit Leader III. A weapon in parentheses describes the definition, not a new class. The entry for Murder With a Twist uses the quest title.
- **Balverines.** Record 1228 has White Balverine references for its brain, attack style and hit location. Record 1229 has a Northern Wastes hit location and matches the Frost Balverine profile. The easy variant has no supported separate title, so it shares Balverine. Monster Guard shares some White Balverine components but has its own brain and different rewards. Its previous label stays.
- **Undead.** Both Ice Horde records match Wraith in the field guide and the frozen undead in the Northern Foothills walkthrough. The weapon identifier says sword while the guide describes a mace, so the menu does not promise a weapon. The basic sword and axe soldiers match Undead Minion. The guide alternates between Chieftain and Lieutenant. The game uses Lieutenant for the weapons and attack style, and the summon achievement guide agrees.
- **Insects.** The starter has a separate definition with no experience or renown reward. The other first-tier wasp differs in health. Beetle names only affect previously unlocked records.
- **Variants.** Weapon descriptions replace arbitrary letters where the game identifies the weapon. When several records have the same supported name, the menu position distinguishes them. Sharing a label does not merge saves, ranks, unlocks or choices. Remaining level numbers and letters are menu distinctions. Retained entries are unchanged from 0.11 and do not imply an independently verified title.

## Evidence and limits

The comparison uses the original normal-mode names.bin and the game.bin described in Audit.txt. Health is an estimate for comparison with the guide, not a live measurement of summoned health. The matching profiles use the creature float following bytes 86 87 B4 78 multiplied by ten, and the integer fields following 4A 68 38 26 and 57 DE 7E 27 in CCreatureDef. The latter two track experience and renown across the guide. There are exceptions. No name was inferred from summon rank alone.

The weapon, attack style and brain columns resolve the object indices following E8 59 0F BA, 23 03 84 B2 and 6F 56 AB B8. The hit location comes from the first entry in CHitLocationsDef. Equipment references can include fallback weapons. They do not guarantee what the summoned actor will equip.

## References

- [Prima Games, Fable Anniversary, Creatures](https://primagames.com/eguides/fable-anniversary-eguide/enemies-a-field-guide-for-the-fearless-and-foolhardy/creatures)
- [Prima Games, Challenge Achievements](https://primagames.com/eguides/fable-anniversary-eguide/quick-reference/achievements-and-avatar-awards/challenge-achievements)
- [Prima Games, Northern Foothills](https://primagames.com/eguides/fable-anniversary-eguide/walkthrough/the-heroes-guild-to-archons-folly/northern-foothills)
- [Prima Games, Twinblade's Tent](https://primagames.com/eguides/fable-anniversary-eguide/walkthrough/darkwood-to-twinblades-camp/twinblades-tent)

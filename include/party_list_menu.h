#ifndef GUARD_PARTY_LIST_MENU_H
#define GUARD_PARTY_LIST_MENU_H

bool8 CreatePartyListMenu(Pokemon *pokeStruct);
u32 sub_8025F68(void);
bool8 sub_802604C(void);
void CleanPartyListMenu(void);
#ifdef SKY_STORY
void SkyPartyListMenuDrinkMode(void);
bool8 SkyPartyListMenuDrinkChosen(void);
#endif

#endif // GUARD_PARTY_LIST_MENU_H

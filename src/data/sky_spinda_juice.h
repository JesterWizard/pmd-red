/* Explorers of Sky's Juice Bar text (MESSAGE/text_e.str 17798-17899), where it
 * differs from spinda_cafe_usa.h. */

static const u8 sSkyOrder[] = _("Order");
static const u8 sSkyGive[] = _("Give");
static const u8 sSkyExit[] = _("Exit");

#define SKY_JUICE_CONFIRM (_(" Use {MOVE_ITEM_0} to make a\ndrink for {NAME_0}?"))
#define SKY_JUICE_GOOD_FEELING (_(" I've got a good feeling about this\ndrink!"))
#define SKY_JUICE_DRANK (_("{CENTER_ALIGN}{NAME_0}\n{CENTER_ALIGN}drank the {MOVE_ITEM_0}!"))
#define SKY_JUICE_FELT_HAPPY (_("{CENTER_ALIGN}{NAME_0} felt happy!"))

#define SKY_JUICE_MIRACLE_DRANK (_("{CENTER_ALIGN}{NAME_0} drank the amazing\n{CENTER_ALIGN}miracle drink!"))
#define SKY_JUICE_MIRACLE_AFTER (_( \
    "{CENTER_ALIGN}!!!!!!!!\n{CENTER_ALIGN}Unbelieeeevable!!{EXTRA_MSG}" \
    "{CENTER_ALIGN}Never before has a heavenly, super-\n{CENTER_ALIGN}special, miracle-combination flavor\n" \
    "{CENTER_ALIGN}like this been experienced!{EXTRA_MSG}" \
    "{CENTER_ALIGN}Right now, right here, {NAME_0} is\n{CENTER_ALIGN}enjoying a flavor that is out of\n{CENTER_ALIGN}this world!"))

/* How Spinda names the drink: "<item> Mix", "Juicy <item>", ... */
static const u8 *const sSkyDrinkNames[] = {
    _("%s Mix"), _("%s Juice"), _("%s Dew"), _("%s Soda"), _("Juicy %s"), _("%s Green Tea"),
    _("%s Shake"), _("%s au Lait"), _("Drinkable %s"), _("%s Milk"), _("%s Tea"), _("%s Broth"),
    _("Hot %s Drink"), _("Pulpy %s"), _("%s Water"), _("%s Beverage"), _("%s Smoothie"), _("%s Puree"),
};

static const u8 *const sSkyFlavors[] = {
    _("{CENTER_ALIGN}A light, rich flavor\n{CENTER_ALIGN}that just melts in your mouth."),
    _("{CENTER_ALIGN}Moderately sweet, the\n{CENTER_ALIGN}natural flavor comes\n{CENTER_ALIGN}bursting forth..."),
    _("{CENTER_ALIGN}A savory fragrance and\n{CENTER_ALIGN}unique bitterness come together\n{CENTER_ALIGN}for a mature flavor..."),
    _("{CENTER_ALIGN}The delicious flavor overwhelms\n{CENTER_ALIGN}your senses and delights\n{CENTER_ALIGN}your digestive system."),
    _("{CENTER_ALIGN}An indescribably wonderful flavor...\n{CENTER_ALIGN}A special blend for the\n{CENTER_ALIGN}discerning Pokémon."),
    _("{CENTER_ALIGN}The various flavors don't clash...\n{CENTER_ALIGN}Instead, they blend together in\n{CENTER_ALIGN}beautiful harmony in this fine drink!"),
};

#define SKY_JUICE_PLUS_ATK (_("{CENTER_ALIGN}{NAME_0}'s Attack strengthened!"))
#define SKY_JUICE_PLUS_SPATK (_("{CENTER_ALIGN}{NAME_0}'s Sp. Attack strengthened!"))
#define SKY_JUICE_PLUS_DEF (_("{CENTER_ALIGN}{NAME_0}'s Defense strengthened!"))
#define SKY_JUICE_PLUS_SPDEF (_("{CENTER_ALIGN}{NAME_0}'s Sp. Defense strengthened!"))
#define SKY_JUICE_PLUS_ALL (_("{CENTER_ALIGN}{NAME_0}'s stats strengthened!"))
#define SKY_JUICE_PLUS_HP (_("{CENTER_ALIGN}{NAME_0}'s Max HP increased by {VALUE_0}."))
#define SKY_JUICE_LEVEL (_("{CENTER_ALIGN}{NAME_0}'s level became {VALUE_0}!"))
#define SKY_JUICE_MOVE (_("{CENTER_ALIGN}{NAME_0}'s move became stronger!"))
#define SKY_JUICE_MOVE_LUCKY (_("{CENTER_ALIGN}Lucky! {NAME_0}'s move\n{CENTER_ALIGN}became much stronger!"))

#define SKY_JUICE_IQ_SLIGHT (_("{CENTER_ALIGN}{NAME_0}'s IQ went up slightly."))
#define SKY_JUICE_IQ_UP (_("{CENTER_ALIGN}{NAME_0}'s IQ went up!"))
#define SKY_JUICE_IQ_BIG (_("{CENTER_ALIGN}{NAME_0}'s IQ went up significantly!"))
#define SKY_JUICE_IQ_HUGE (_("{CENTER_ALIGN}{NAME_0}'s IQ went up tremendously!"))
#define SKY_JUICE_IQ_LEARNED (_("{CENTER_ALIGN}{NAME_0} learned the IQ Skill\n{CENTER_ALIGN}{COLOR CYAN}{MOVE_ITEM_1}{RESET}!"))

/* The item list's submenu (Give / Info / Exit), right of the list. */
static const WindowTemplate sSkyItemMenuWin = {0, WINDOW_TYPE_NORMAL, {20, 4}, 6, 5, 5, 0, NULL};

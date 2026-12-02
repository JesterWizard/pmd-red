/* Chimecho Assembly's lines: EoS's MESSAGE/text_e.str (NA) 1042, 1053, 1054,
 * 1062-1064 ([kind:] is {POKEMON_6}, Chimecho): the greeting is the first
 * menu's prompt, "anything else?" the next ones'. */
static const WindowTemplate sAssemblyDummyWin = WIN_TEMPLATE_DUMMY;

ALIGNED(4) static const u8 sAssemblyMembers[] = _("Members");

ALIGNED(4) static const u8 sAssemblyWelcome[] = _(
    " Hello, there! Welcome to\n"
    "{POKEMON_6} Assembly!");

ALIGNED(4) static const u8 sAssemblyAnythingElse[] = _(
    " Did you need me for anything\n"
    "else?");

ALIGNED(4) static const u8 sAssemblyInfo[] = _(
    " Using my Assembly, you can\n"
    "choose which of your team members you'd like\n"
    "to assemble for an exploration outing.{EXTRA_MSG}"
    " The members you choose don't\n"
    "show up here, though!{EXTRA_MSG}"
    " They'll wait for you near where\n"
    "you head out of town to a dungeon!");

ALIGNED(4) static const u8 sAssemblyBye[] = _(
    " May your exploration go well!");

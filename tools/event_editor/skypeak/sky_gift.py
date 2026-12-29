#!/usr/bin/env python3
"""Writes the Sky Gift flows into the scenes: Shaymin's Delivery Service's
"Send" and "Info" (EoS's D73P11A us3106) and the replies at Spinda's Cafe
(EoS's P01P04A us3111), driven by SKY_GIFT (include/sky_delivery.h).

    python3 tools/event_editor/skypeak/sky_gift.py     (from the repository root)
"""
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parents[3]
FRIENDS = ["Guildmaster", "Chatot", "Diglett", "Dugtrio", "Sunflora", "Loudred", "Corphish", "Chimecho",
           "Bidoof", "Croagunk", "{NAME_1}"]
# EoS's thank-you lines (P01P04A us3111), shortened
REPLIES = [
    ["Thank you for\\nthe {COLOR PINK}Sky Gift{RESET}!", "I am so happy!\\nEven though it wasn't a Perfect Apple!",
     "Please accept this token of thanks.\\n--Wigglytuff"],
    ["Thanks for the {COLOR PINK}Sky Gift{RESET}!", "I was honestly surprised to\\nsee a gift from you.",
     "This is my thank-you.\\n--Chatot"],
    ["Thank you so very much for the\\n{COLOR PINK}Sky Gift{RESET}!", "Please accept this thank-you.\\n--Diglett"],
    ["Thank you so much for the\\n{COLOR PINK}Sky Gift{RESET}!", "Here's a thanks!\\n--Dugtrio"],
    ["A {COLOR PINK}Sky Gift{RESET}? For me?\\nThank you!", "Here's something in return.\\n--Sunflora"],
    ["WHOA! A {COLOR PINK}SKY GIFT{RESET}!\\nTHANK YOU!", "THIS IS FOR YOU!\\n--Loudred"],
    ["Hey, hey! Thanks for the\\n{COLOR PINK}Sky Gift{RESET}!", "Take this, hey!\\n--Corphish"],
    ["Thank you for the lovely\\n{COLOR PINK}Sky Gift{RESET}!", "Please take this.\\n--Chimecho"],
    ["Golly! A {COLOR PINK}Sky Gift{RESET}!\\nThank you, yup yup!", "Here's something back!\\n--Bidoof"],
    ["Meh-heh-heh! A {COLOR PINK}Sky Gift{RESET}...", "A fair trade.\\n--Croagunk"],
    ["Thank you for the {COLOR PINK}Sky Gift{RESET}!", "I'm so glad we're a team.\\n--{NAME_1}"],
]
PAGE = 7  # friends on the menu's first page
INFO = [
    "Shaymin's Delivery Service will\\nsend {COLOR PINK}Sky Gift{RESET}s to your friends for you.",
    "Handing out gifts in person is so\\nvery exciting...",
    "But delivering a gift that is\\nunexpected is also a wonderful surprise,\\ndon't you think?",
    "To a person you like, or to\\nsomeone that's helped you...",
    "If the person you sent a gift to\\nsends a reply in return...",
    "We'll pass that reply on to\\nSpinda to deliver, so please check with him,\\nOK?",
]


def npc(text, who="TALK_A"):
    return f'    MSG_NPC who={who} text=" {text}"'


def delivery():
    out = ["  LABEL 8",
           '    ASK2 flag=FALSE default=-1 who=TALK_A text=" Send a {COLOR PINK}Sky Gift{RESET} to a friend?"',
           '    CHOICE label=5 text="Send"', '    CHOICE label=6 text="Info"', '    CHOICE label=7 text="Cancel"',
           "    JUMP_LABEL 7",
           "  LABEL 6"] + [npc(t) for t in INFO] + ["    JUMP_LABEL 8",
           "  LABEL 7", npc("Come back anytime you want to\\nsend a gift!"), "    TEXTBOX_CLEAR",
           "    JUMP_SCRIPT END_TALK",
           "  LABEL 5", "    SKY_GIFT op=0   # a Sky Gift in the bag?", "    COND_EQUAL 1 9",
           npc("You don't have a {COLOR PINK}Sky Gift{RESET}\\nin your Treasure Bag."), "    JUMP_LABEL 7",
           "  LABEL 9", '    ASK2 flag=FALSE default=-1 who=TALK_A text=" Who will you send it to?"']
    # two pages: a script menu takes 8 choices (gChoices)
    out += [f'    CHOICE label={10 + k} text="{n}"' for k, n in enumerate(FRIENDS[:PAGE])]
    out += ['    CHOICE label=62 text="More"', "    JUMP_LABEL 7",
            "  LABEL 62", '    ASK2 flag=FALSE default=-1 who=TALK_A text=" Who will you send it to?"']
    out += [f'    CHOICE label={10 + k} text="{n}"' for k, n in enumerate(FRIENDS) if k >= PAGE]
    out += ['    CHOICE label=9 text="Back"', '    CHOICE label=7 text="Cancel"', "    JUMP_LABEL 7"]
    for k, n in enumerate(FRIENDS):
        out += [f"  LABEL {10 + k}", f"    SKY_GIFT op={1 + k}", f"    COND_EQUAL 2 {50 + k}",
                f'    ASK2 flag=FALSE default=-1 who=TALK_A text=" Is it OK to send it to\\n{n}?"',
                f'    CHOICE label={30 + k} text="Yes"', '    CHOICE label=9 text="No"', "    JUMP_LABEL 9",
                f"  LABEL {30 + k}", f"    SKY_GIFT op={21 + k}",
                npc("OK. That's one {COLOR PINK}Sky Gift{RESET}, to be\\nsent to %s!" % n), "    JUMP_LABEL 61",
                f"  LABEL {50 + k}", npc("We are currently sending a gift\\nto %s." % n),
                npc("Maybe there will be a reply, so\\nplease wait a little while to send another one."),
                npc("If there is any reply, Spinda will\\ndeliver it. Please check with him."), "    TEXTBOX_CLEAR",
                "    JUMP_SCRIPT END_TALK"]
    out += ["  LABEL 61", '    ASK2 flag=FALSE default=-1 who=TALK_A text=" Anything else we can do?"',
            '    CHOICE label=5 text="Yes"', '    CHOICE label=7 text="No"', "    JUMP_LABEL 7", "end"]
    return "\n".join(out)


def packages():
    out = ["  LABEL 90   # Shaymin's Delivery Service's replies (EoS us3111)", "    SKY_GIFT op=40",
           "    COND_EQUAL 0 91", "    COND_EQUAL 2 92"]
    out += [f"    COND_EQUAL {10 + k} {100 + k}" for k in range(len(FRIENDS))]
    out += ["    JUMP_LABEL 91", "  LABEL 92",
            npc("There is a package here for you,\\nbut your Treasure Bag is full."), "    TEXTBOX_CLEAR",
            "    JUMP_LABEL 91"]
    for k, n in enumerate(FRIENDS):
        out += [f"  LABEL {100 + k}", npc("Oh! There is a package here\\nfor you!"),
                f'    MSG_INSTANT text="{{CENTER_ALIGN}}It\'s a gift from {n}!"']
        out += [f'    MSG_INSTANT text="{{CENTER_ALIGN}}{t}"' for t in REPLIES[k]]
        out += ["    JUMP_LABEL 93"]
    out += ["  LABEL 93",
            '    MSG_INSTANT text="{CENTER_ALIGN}Inside was the\\n{CENTER_ALIGN}{COLOR GREEN}{MOVE_ITEM_0}{RESET}!"',
            "    TEXTBOX_CLEAR", "    JUMP_LABEL 90", "  LABEL 91"]
    return "\n".join(out)


def main():
    p = ROOT / "events/sky/scenes/sky_d13p02_scenes.scene"
    s = p.read_text()
    start = s.index("script g53_talk_us3106 ")
    end = s.index("\nend\n", start) + len("\nend\n")
    body = s[start:end]
    body = body[:body.index('    ASK2 flag=FALSE default=-1 who=TALK_A text=" Send a ')] \
        if "  LABEL 8\n" not in body else body[:body.index("  LABEL 8\n")]
    s = s[:start] + body + delivery() + "\n" + s[end:]
    # A kind holds one ground actor, and the last one added gives it its
    # script: keep only the desk's Shaymin in the village's free roams, or
    # the desk says another Shaymin's line.
    for name in ("g53_s2_lives", "g53_s3_lives"):
        start = s.index(f"actors {name}\n")
        end = s.index("\nend\n", start)
        rows = [r for r in s[start:end].split("\n")
                if "kind=SKY_LIVES_SHEIMI " not in r or "g53_talk_us3106" in r]
        s = s[:start] + "\n".join(rows) + s[end:]
    p.write_text(s)

    p = ROOT / "events/sky/scenes/sky_d02p02_scenes.scene"
    s = p.read_text()
    juice = "    SPECIAL_TEXT SPECIAL_TEXT_SPINDA_JUICE_BAR 0 0"
    s = re.sub(r"  LABEL 90   # Shaymin.*?\n  LABEL 91\n", "", s, flags=re.S)
    assert juice in s
    s = s.replace(juice, packages() + "\n" + juice)
    p.write_text(s)


if __name__ == "__main__":
    main()

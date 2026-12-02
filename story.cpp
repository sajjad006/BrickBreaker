#include "story.h"

namespace Story {

namespace {

const Chapter CHAPTER_LIST[CHAPTERS] = {
    { "SUNLIT MEADOW",   "SUN SHARD",  0x6ad06a },
    { "CRYSTAL CAVERNS", "MOON SHARD", 0x5ac8ff },
    { "SHADOW SPIRE",    "STAR SHARD", 0xc060ff }
};

const unsigned ROW3 = 1u << 3, ROW4 = 1u << 4, ROW5 = 1u << 5, ROW6 = 1u << 6;

// Every level adds one new idea, taught by its tip and its intro:
//   1 sparks   2 bumpers   3 swaying rows   4 bombs   5 GUARDIAN: Solgrim
//   6 ice floes   7 ghosts   8 levers + gates   9 moving bumpers
//   10 GUARDIAN: Glacia   11 shades   12 shadow bricks   13-14 everything
//   15 Morvax
const Level LEVEL_LIST[LEVELS] = {
    // ------------------------------------------------------------------
    // CHAPTER I - SUNLIT MEADOW
    // ------------------------------------------------------------------
    { "FIRST LIGHT",
      { "............",
        "............",
        "...11S111...",
        "..11111111..",
        ".1S111111S1.",
        "..11111111..",
        "............",
        "............" },
      105.0, 40.0, 26, 0, NO_BOSS, 0, 0,
      "BREAK THE GOLD CAGES AND CATCH THE SPARKS!",
      { { NARRATOR, "LONG AGO THE PRISM HEART FILLED THE KINGDOM OF LUMINA WITH LIGHT. "
                    "ITS GLOW KEPT THE FIELDS GREEN AND THE NIGHTS SAFE." },
        { NARRATOR, "THEN MORVAX THE SHADOW WEAVER SHATTERED IT. HE SEALED THE LIGHT IN "
                    "WALLS OF ENCHANTED BRICK, AND CAGED THE LIVING SPARKS OF LUMINA." },
        { ELDER,    "WAKE UP, WARDEN! YOU ARE THE LAST ONE WHO CAN WIELD THE SPARK ORB. "
                    "BREAK THE WALLS AND SET THE LIGHT FREE!" },
        { ELDER,    "SEE THE GOLDEN CAGES? A SPARK IS TRAPPED IN EACH. BREAK THE CAGE, "
                    "THEN CATCH THE SPARK BEFORE IT FALLS INTO THE DARK." } },
      { { PIP,      "WHEEE! I'M FREE! I'M PIP - YOU JUST SAVED ME! THE OTHER SPARKS "
                    "ARE MY FAMILY... WILL YOU HELP ME FIND THEM?" } } },

    { "MEADOW PATH",
      { "............",
        "11111..11111",
        "12S21..12S21",
        "11111..11111",
        "............",
        "..O......O..",
        "............",
        "............" },
      110.0, 38.0, 26, 0, NO_BOSS, 0, 0,
      "BUMPERS BOUNCE THE ORB - AIM FOR THEM!",
      { { PIP, "THE MEADOW PATH! MY BROTHERS ARE CAGED UP AHEAD. "
               "ORANGE BRICKS ARE TOUGH - HIT THEM TWICE." },
        { PIP, "OOH, AND THOSE ROUND FLOWER BUMPERS? THEY BOUNCE YOUR ORB LIKE CRAZY. FUN!" } },
      {} },

    { "WILDFLOWER HILL",
      { "....2H22....",
        "...211112...",
        "..21S11S12..",
        ".2111111112.",
        "............",
        "..22222222..",
        "...111111...",
        "............" },
      115.0, 36.0, 24, 15, NO_BOSS, ROW5 | ROW6, 0,
      "SWAYING ROWS! TIME YOUR SHOTS. DODGE SKULLS.",
      { { MORVAX, "WHO DARES TOUCH MY WALLS? A CHILD WITH A PADDLE? HOW AMUSING." },
        { PIP,    "THAT'S HIM - MORVAX! SEE THE CAPSULES WITH A SKULL? "
                  "THOSE ARE HIS CURSES. DODGE THEM!" },
        { PIP,    "AND THE WIND UP HERE MAKES SOME BRICKS SWAY. WATCH THEM MOVE, THEN STRIKE." } },
      { { MORVAX, "HMPH. A LUCKY CHILD. ENJOY YOUR MEADOW WHILE IT LASTS." },
        { PIP,    "HE SOUNDED WORRIED, DIDN'T HE? HE DID. I HEARD IT!" } } },

    { "POWDER KEGS",
      { "............",
        "111111111111",
        "1B11S1B11S1B",
        "111111111111",
        "............",
        ".2222222222.",
        ".22B2SS2B22.",
        "............" },
      120.0, 36.0, 24, 18, NO_BOSS, ROW5 | ROW6, 0,
      "HIT A BOMB TO BLOW UP EVERYTHING AROUND IT",
      { { ELDER, "CAREFUL! THE DARK BRICKS WITH A FUSE ARE FIRE-POWDER. "
                 "ONE HIT AND THEY BLOW UP EVERYTHING AROUND THEM." },
        { PIP,   "SO... WE WANT TO HIT THEM. A LOT. RIGHT? "
                 "JUST CATCH MY COUSINS WHEN THEIR CAGES POP!" } },
      {} },

    { "THE SUN GATE",
      { "............",
        "............",
        "............",
        "..22222222..",
        "#2S1O..O1S2#",
        ".1111111111.",
        "............",
        "............" },
      115.0, 38.0, 26, 10, BOSS_GOLEM, ROW5, 0,
      "SOLGRIM'S ROCKS STUN YOUR PADDLE - DODGE!",
      { { NARRATOR, "THE SUN GATE RISES OVER THE MEADOW. BEFORE IT STANDS SOLGRIM, THE STONE "
                    "GOLEM WHO GUARDED LUMINA FOR A THOUSAND YEARS." },
        { ELDER,    "MORVAX HAS POISONED HIS HEART WITH SHADOW. DO NOT HATE HIM, WARDEN. "
                    "STRIKE HIM WITH LIGHT AND WAKE HIM UP!" },
        { SOLGRIM,  "NONE... SHALL... PASS. THE MASTER... COMMANDS... IT." } },
      { { SOLGRIM,  "THE SHADOW... LIFTS. WARDEN... I REMEMBER NOW. "
                    "FORGIVE ME, AND TAKE WHAT I GUARDED." },
        { NARRATOR, "THE GATE OPENS. A WARM GOLDEN LIGHT RISES INTO THE SKY: "
                    "THE SUN SHARD IS FREE!" },
        { ELDER,    "THE MEADOW BREATHES AGAIN. THE NEXT SHARD LIES DEEP BENEATH "
                    "THE MOUNTAINS, IN THE CRYSTAL CAVERNS." } } },

    // ------------------------------------------------------------------
    // CHAPTER II - CRYSTAL CAVERNS
    // ------------------------------------------------------------------
    { "FROZEN DESCENT",
      { "............",
        "..11111111..",
        "...22S222...",
        "..33333333..",
        "...22222S...",
        "..11S11111..",
        "............",
        "............" },
      128.0, 36.0, 24, 22, NO_BOSS, 0x3eu, 0,
      "THE ICE FLOES DRIFT. WAIT FOR YOUR OPENING.",
      { { NARRATOR, "BENEATH THE MOUNTAINS THE CRYSTAL CAVERNS GLITTER, COLD AND SILENT. "
                    "FLOES OF ICE DRIFT IN THE DARK." },
        { MORVAX,   "YOU FREED MY GOLEM? HOW BRAVE. YOU WILL NEVER LEAVE MY CAVERNS." } },
      {} },

    { "GHOST LIGHTS",
      { "............",
        "GGGG....GGGG",
        "GS2G....G2SG",
        "GGGG....GGGG",
        "....GGGG....",
        "....GS2G....",
        "....GGGG....",
        "O1111111111O" },
      132.0, 34.0, 22, 25, NO_BOSS, 0, 0,
      "GHOST BRICKS FADE: STRIKE WHEN THEY ARE SOLID",
      { { PIP, "WHOA, THESE PALE BRICKS FLICKER IN AND OUT! YOUR ORB "
               "PASSES RIGHT THROUGH THEM WHILE THEY ARE FADED." },
        { PIP, "MY SISTERS ARE IN THERE! WAIT UNTIL THE GHOSTS ARE SOLID, THEN STRIKE!" } },
      { { NARRATOR, "AS THE GHOST LIGHTS FADE, SOFT VOICES ECHO THROUGH THE CAVE: "
                    "THE LOST SPARKS OF LUMINA, THANKING THEIR WARDEN." },
        { PIP,      "THEY'RE MY FAMILY... YOU'RE BRINGING THEM HOME!" } } },

    { "CRYSTAL VAULT",
      { "............",
        "#3S33SS33S3#",
        "#3333333333#",
        "#XXXXXXXXXX#",
        "............",
        "22B222222B22",
        "2222K..K2222",
        "............" },
      136.0, 34.0, 22, 25, NO_BOSS, 0, 0,
      "HIT A LEVER TO OPEN THE CRYSTAL GATES",
      { { ELDER, "A CRYSTAL VAULT! MORVAX LOCKED FOUR SPARKS BEHIND GATES. "
                 "YOUR ORB CAN FALL THROUGH THEM, BUT NEVER RISE." },
        { PIP,   "SEE THE LEVERS? HIT ONE AND THE GATES OPEN FOR A FEW SECONDS. "
                 "QUICK, BEFORE THEY SHUT!" } },
      {} },

    { "MIRROR HALLS",
      { "GGGGGGGGGGGG",
        "3.3.3..3.3.3",
        "BGGGGGGGGGGB",
        "3.3S3..3S3.3",
        "............",
        ".2222222222.",
        "..2O2..2O2..",
        "............" },
      140.0, 34.0, 22, 28, NO_BOSS, ROW5 | ROW6, 0,
      "MOVING BUMPERS! USE THEM TO REACH THE TOP",
      { { PIP,   "MIRRORS EVERYWHERE... AND THE BUMPERS ARE MOVING! "
                 "I SEE SO MANY PIPS. HI, PIPS!" },
        { ELDER, "IF YOU SEE A FIREBALL, GRAB IT - IT BURNS RIGHT THROUGH BRICKS." } },
      {} },

    { "THE MOON GATE",
      { "............",
        "............",
        "............",
        "..33333333..",
        "#3S2O22O2S3#",
        ".2222222222.",
        "............",
        "............" },
      135.0, 36.0, 26, 15, BOSS_WYRM, ROW5, 0,
      "GLACIA SPITS ICE: KEEP MOVING!",
      { { NARRATOR, "AT THE HEART OF THE CAVERNS COILS GLACIA, THE CRYSTAL WYRM. "
                    "HER SONG ONCE MADE THE MOON SHARD SHINE." },
        { GLACIA,   "SSSO... THE LITTLE LIGHT COMESSS. MY MASSSTER SAYS YOU MUST FREEZE." },
        { PIP,      "SHE'S UNDER HIS SPELL, JUST LIKE SOLGRIM WAS. WAKE HER UP, WARDEN!" } },
      { { GLACIA,   "MY MIND IS CLEAR AGAIN... THANK YOU, LITTLE ONE. THE MOON SHARD IS YOURS." },
        { NARRATOR, "SILVER LIGHT FLOODS THE CAVERNS. THE MOON SHARD IS FREE!" },
        { ELDER,    "ONLY THE STAR SHARD REMAINS - AND MORVAX KEEPS IT AT THE TOP "
                    "OF HIS SHADOW SPIRE." },
        { MORVAX,   "COME THEN, LITTLE WARDEN. CLIMB MY SPIRE. I WILL BE WAITING." } } },

    // ------------------------------------------------------------------
    // CHAPTER III - SHADOW SPIRE
    // ------------------------------------------------------------------
    { "OBSIDIAN STAIRS",
      { "44........44",
        "3344....4433",
        "2233S44S3322",
        "112233332211",
        "..11222211..",
        "....1111....",
        "............",
        "............" },
      145.0, 34.0, 20, 30, NO_BOSS, 0, 7,
      "SHADES DROP CURSES - HIT THEM WITH THE ORB!",
      { { NARRATOR, "A BLACK TOWER PIERCES THE STORM CLOUDS. SHADES - STOLEN LIGHT, "
                    "TWISTED INTO SERVANTS - CIRCLE ITS FLOORS." },
        { PIP,      "THE SHADES DROP CURSES! KNOCK THEM OUT OF THE AIR. "
                    "AND PURPLE BRICKS TAKE FOUR HITS. DEEP BREATHS." } },
      {} },

    { "STORMWALL",
      { "2R2R2RR2R2R2",
        "##X##XX##X##",
        "2S2G2G2G2S2G",
        "G2G2G2G2G2G2",
        "..##....##..",
        "1B11K..K11B1",
        "111111111111",
        "............" },
      150.0, 32.0, 20, 32, NO_BOSS, 0, 10,
      "SHADOW BRICKS GROW BACK! BE QUICK.",
      { { MORVAX, "TURN BACK. EVERY WALL YOU BREAK, MY SHADOW BUILDS AGAIN." },
        { ELDER,  "THE DARK BRICKS WITH AN EYE REGROW IF YOU ARE SLOW. USE THE "
                  "LEVERS TO REACH THEM, AND KEEP UP THE PACE!" } },
      { { MORVAX, "ENOUGH! WHY WON'T YOU STOP?!" },
        { ELDER,  "HIS VOICE SHAKES, WARDEN. THE SPIRE ITSELF IS STARTING TO CRACK." } } },

    { "THE LONG DARK",
      { "4.4.4.4.4.4.",
        ".3.3.3.3.3.3",
        "G.G.G.G.G.G.",
        ".R2R2SS2R2R.",
        "2B22222222B2",
        "............",
        "..O..OO..O..",
        "............" },
      155.0, 32.0, 20, 35, NO_BOSS, ROW3, 8,
      "SHADES, SHADOW BRICKS, DARKNESS. STAY CALM.",
      { { ELDER, "DO NOT LISTEN TO HIM, WARDEN. EVERY SPARK YOU FREED STANDS BEHIND YOU NOW." },
        { PIP,   "WE'RE ALL HERE! ALL MY FAMILY IS CHEERING FOR YOU!" } },
      {} },

    { "THE LAST GATE",
      { "H#44444444#H",
        "##3S3333S3##",
        "3B33333333B3",
        "#XXXGGGGXXX#",
        ".2222222222.",
        ".22R2..2R22.",
        "1#1K1..1K1#1",
        "111111111111" },
      160.0, 32.0, 20, 35, NO_BOSS, ROW4 | ROW5, 9,
      "LEVERS, GATES, SHADES... EVERYTHING AT ONCE!",
      { { PIP, "THE LAST GATE BEFORE THE TOP... I'M SCARED. BUT I'M RIGHT HERE WITH YOU." } },
      { { NARRATOR, "THE LAST GATE FALLS. A STAIRWAY OF SHADOW LEADS TO THE CROWN "
                    "OF THE SPIRE, WHERE THE STORM IS LOUDEST." },
        { PIP,      "WHATEVER HAPPENS UP THERE... THANK YOU, WARDEN. FOR EVERYTHING." } } },

    { "CROWN OF THE SPIRE",
      { "............",
        "............",
        "............",
        "#.11111111.#",
        "..2.2..2.2..",
        "...O....O...",
        "............",
        "............" },
      145.0, 34.0, 24, 25, BOSS_MORVAX, ROW5, 9,
      "HIT MORVAX! DODGE HIS BOLTS AND SHADES",
      { { NARRATOR, "THE FINAL QUEST. AT THE TOP OF THE SPIRE, WRAPPED IN A STORM OF "
                    "SHADOW, MORVAX HOLDS THE STAR SHARD." },
        { MORVAX,   "SO, THE LITTLE WARDEN ARRIVES AT LAST. I WAS THE WARDEN ONCE, "
                    "CHILD. I KNOW HOW THIS STORY ENDS." },
        { ELDER,    "MORVAX... MY OLD APPRENTICE. HE FEARED THE LIGHT WOULD FADE, SO HE "
                    "TRIED TO HOARD IT ALL. STOP HIM, WARDEN!" },
        { PIP,      "HIT HIM WITH THE ORB! HIS BOLTS FREEZE YOUR PADDLE - DODGE THEM!" } },
      { { MORVAX,   "THE LIGHT... IT IS SO WARM... I ONLY WANTED IT TO NEVER FADE..." },
        { NARRATOR, "THE SHADOW BREAKS. ALL THAT IS LEFT OF MORVAX IS A SMALL, TIRED "
                    "SPARK. THE THREE SHARDS JOIN, AND THE PRISM HEART BLAZES ONCE MORE." },
        { ELDER,    "EVEN HE CAN BE FORGIVEN. THE PRISM HEART HAS LIGHT ENOUGH FOR ALL OF US." },
        { PIP,      "WE DID IT! WARDEN... YOU'RE THE BRIGHTEST LIGHT IN ALL OF LUMINA." } } }
};

// One line per level, said while you play (when half the wall is down;
// on the boss levels when the boss gets angry)
const Page MID_LIST[LEVELS] = {
    { ELDER,   "WELL DONE! EVERY BRICK YOU BREAK LETS A LITTLE LIGHT BACK INTO THE WORLD." },
    { PIP,     "DID YOU SEE THAT BOUNCE? DO IT AGAIN!" },
    { MORVAX,  "BREAK ALL THE BRICKS YOU LIKE. I HAVE THOUSANDS MORE." },
    { PIP,     "BOOM! OKAY, THAT WAS AMAZING." },
    { SOLGRIM, "MY... HEAD... THE LIGHT... IT HURTS... AND IT HELPS..." },
    { PIP,     "BRRR... IT'S COLD DOWN HERE. HIT HARDER, IT'LL WARM US UP!" },
    { PIP,     "TIMING IS EVERYTHING WITH GHOSTS. WAIT FOR THEM... NOW!" },
    { MORVAX,  "MY VAULT WILL HOLD. YOUR LITTLE FRIENDS STAY WITH ME." },
    { PIP,     "I SEE MY REFLECTION IN EVERY MIRROR. SO MANY PIPS!" },
    { GLACIA,  "THE SSSONG... I CAN HEAR IT AGAIN... KEEP SSSHINING..." },
    { PIP,     "THESE STAIRS NEVER END... BUT NEITHER DO WE!" },
    { MORVAX,  "THE STORM ANSWERS TO ME. YOUR LUCK WILL RUN OUT." },
    { ELDER,   "EVEN IN THE DEEPEST DARK, ONE SPARK IS ENOUGH TO SEE BY." },
    { PIP,     "THE GATE IS CRACKING! I CAN SEE THE TOP OF THE SPIRE!" },
    { MORVAX,  "YOU HURT ME?! NO ONE HURTS MORVAX! SHADES, TO ME!" }
};

} // namespace

const Level &level(int n)
{
    if (n < 1) n = 1;
    if (n > LEVELS) n = LEVELS;
    return LEVEL_LIST[n - 1];
}

const Page &midLine(int n)
{
    if (n < 1) n = 1;
    if (n > LEVELS) n = LEVELS;
    return MID_LIST[n - 1];
}

const Chapter &chapter(int c)
{
    if (c < 0) c = 0;
    if (c >= CHAPTERS) c = CHAPTERS - 1;
    return CHAPTER_LIST[c];
}

int chapterOf(int n)
{
    if (n < 1) n = 1;
    if (n > LEVELS) n = LEVELS;
    return (n - 1) / LEVELS_PER_CHAPTER;
}

const char *speakerName(int s)
{
    switch (s) {
    case ELDER:   return "ELDER OWYN";
    case PIP:     return "PIP";
    case MORVAX:  return "MORVAX";
    case SOLGRIM: return "SOLGRIM";
    case GLACIA:  return "GLACIA";
    default:      return "";
    }
}

const char *bossName(int kind)
{
    switch (kind) {
    case BOSS_GOLEM: return "SOLGRIM";
    case BOSS_WYRM:  return "GLACIA";
    default:         return "MORVAX";
    }
}

int pageCount(const Page *pages)
{
    int n = 0;
    while (n < MAX_PAGES && pages[n].text) ++n;
    return n;
}

} // namespace Story

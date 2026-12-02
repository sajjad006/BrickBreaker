#ifndef STORY_H
#define STORY_H

// Story mode data: the levels of the campaign (layouts, difficulty and the
// special mechanic of each level), the dialogue shown before / after them and
// the chapters they belong to.
//
// THE TALE OF LUMINA
//   Morvax the Shadow Weaver shattered the Prism Heart, sealed its light
//   inside walls of enchanted brick and caged the living sparks of Lumina.
//   The Warden (the player) frees the sparks level by level, wakes the two
//   corrupted guardians of the Sun and Moon Gates, and finally faces Morvax
//   - the Elder's fallen apprentice - at the top of his Shadow Spire.
namespace Story {

enum {
    LEVELS             = 15,
    CHAPTERS           = 3,
    LEVELS_PER_CHAPTER = 5,
    MAX_PAGES          = 4
};

enum Speaker { NARRATOR = 0, ELDER, PIP, MORVAX, SOLGRIM, GLACIA };

// who waits at the end of a level (Level::boss)
enum BossKind { NO_BOSS = 0, BOSS_GOLEM, BOSS_WYRM, BOSS_MORVAX };

struct Page { int speaker; const char *text; };

// Layout characters, 12 per row:
//   '.' empty   '1'..'4' brick that needs that many hits   '#' solid (unbreakable)
//   'H' heart brick (+1 life)   'B' bomb brick (blows up its neighbours)
//   'G' ghost brick (fades in and out; the ball passes through it while faded)
//   'S' spark cage: breaking it frees a spark - catch it with the paddle!
//   'O' bumper: unbreakable, bounces the ball off like a pinball bumper
//   'K' lever: hit it to open every gate 'X' for a few seconds
//   'X' crystal gate: stops the ball going up while closed (never going down)
//   'R' shadow brick: grows back a few seconds after it is broken
struct Level {
    const char *name;
    const char *rows[8];
    double   speed;             // ball speed (pixels per second) at the start
    double   paddle;            // paddle width in pixels
    int      dropPct;           // chance (percent) that a broken brick drops a capsule
    int      cursePct;          // share (percent) of the capsules that are curses
    int      boss;              // BossKind: a guardian / Morvax fights back
    unsigned moveRows;          // bit r set: brick row r sways from side to side
    int      shadeEvery;        // seconds between Morvax's flying shades (0 = none)
    const char *tip;            // one line shown before the ball is launched
    Page   intro[MAX_PAGES];    // shown before the level (a null text ends the list)
    Page   outro[MAX_PAGES];    // shown after the level is cleared
};

struct Chapter { const char *name; const char *shard; unsigned color; };

const Level   &level(int n);            // n = 1 .. LEVELS
const Page    &midLine(int n);          // said during level n when half the wall is down
                                        // (on a boss level: when the boss gets angry)
const Chapter &chapter(int c);          // c = 0 .. CHAPTERS - 1
int            chapterOf(int n);        // chapter index of level n
const char    *speakerName(int s);
const char    *bossName(int kind);
int            pageCount(const Page *pages);

} // namespace Story

#endif // STORY_H

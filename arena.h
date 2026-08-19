#define MAX_ARENAS          32
#define MAX_TEAMS           256
#define MAX_ARENA_SKINS     7

typedef enum {
    ASTATE_WARMUP,
    ASTATE_COUNTDOWN,
    ASTATE_FIGHTING,
    ASTATE_ROUNDEND,
    ASTATE_INTERMISSION,
    ASTATE_RESULTS,
    ASTATE_NEXTROUND
} arenastate_t;

#define FIGHT_SPECTATING        0
#define FIGHT_ALIVE             1
#define FIGHT_DEAD              2

#define MOD_GRAPPLE             34

#define STAT_LINEPOSITION       19

#define STAT_CTF_ID_VIEW        20

#define MAX_STATUS_TEAMS        2
#define MAX_STATUS_MEMBERS      4

typedef enum {
    CTF_GRAPPLE_STATE_FLY,
    CTF_GRAPPLE_STATE_PULL,
    CTF_GRAPPLE_STATE_HANG
} ctfgrapplestate_t;

#define CTF_GRAPPLE_SPEED       650 // speed of grapple in flight
#define CTF_GRAPPLE_PULL_SPEED  650 // speed player is pulled at

typedef struct motd_s {
    char            *line;
    struct motd_s   *next;
    struct motd_s   *prev;
} motd_t;

typedef struct team_s {
    char        *name;
    int         teamnum;
    int         arenanum;
    int         wins;

    qmenu_t     arenalink;

    bool    locked;

    int         side;

    int         skin;

    bool    fighting;

    bool    outofline;
} team_t;

#define TEAM(node)  ((team_t *)(node)->it)

typedef struct arena_settings_s {
    int         playersperteam;
    int         rounds;
    int         weapons;
    int         armor;
    int         health;
    int         minping;
    int         maxping;
    int         rocket_speed;
    int         shells, bullets, slugs, grenades, rockets, cells;

    int         startdelay;

    int         fastswitch;
    int         armorprotect;
    int         healthprotect;
    bool    fallingdamage;

    bool    allow_voting_armor;
    bool    allow_voting_health;
    bool    allow_voting_minping;
    bool    allow_voting_maxping;
    bool    allow_voting_playersperteam;
    bool    allow_voting_rounds;
    bool    allow_voting_maxteams;
    bool    allow_voting_armorprotect;
    bool    allow_voting_healthprotect;
    bool    allow_voting_shotgun;
    bool    allow_voting_supershotgun;
    bool    allow_voting_machinegun;
    bool    allow_voting_chaingun;
    bool    allow_voting_grenadelauncher;
    bool    allow_voting_rocketlauncher;
    bool    allow_voting_hyperblaster;
    bool    allow_voting_railgun;
    bool    allow_voting_bfg;
    bool    allow_voting_fallingdamage;

    bool    locked;
    bool    competition;
    bool    scorebydamage;
    bool    changed;
} arena_settings_t;

typedef struct arena_proposal_s {
    float       proposetime;
    arena_settings_t    proposed;
    int         votetries;
    int         votes_yes, votes_no;
    edict_t     *proposer;
} arena_proposal_t;

typedef struct arena_s {
    int         numteams;
    int         _arena_unidentified0;

    qmenu_t     waitingteams;

    qmenu_t     activeteams;

    arenastate_t    state;

    bool    teamplay;

    int         countdown_next_tick;

    int         countdown;

    bool    active;

    char        msg[160];

    char        vs[64];

    int         playersperteam;

    int         rounds;

    int         weapons;

    int         armor;
    int         health;

    int         minping, maxping;

    int         rocket_speed;

    int         shells, bullets, slugs, grenades, rockets, cells;

    int         startdelay;

    int         fastswitch;
    int         armorprotect;
    int         healthprotect;
    bool    fallingdamage;

    bool    allow_voting_armor;
    bool    allow_voting_health;
    bool    allow_voting_minping;
    bool    allow_voting_maxping;
    bool    allow_voting_playersperteam;
    bool    allow_voting_rounds;
    bool    allow_voting_maxteams;
    bool    allow_voting_armorprotect;
    bool    allow_voting_healthprotect;
    bool    allow_voting_shotgun;
    bool    allow_voting_supershotgun;
    bool    allow_voting_machinegun;
    bool    allow_voting_chaingun;
    bool    allow_voting_grenadelauncher;
    bool    allow_voting_rocketlauncher;
    bool    allow_voting_hyperblaster;
    bool    allow_voting_railgun;
    bool    allow_voting_bfg;
    bool    allow_voting_fallingdamage;

    bool    locked;

    bool    competition;
    bool    scorebydamage;

    bool    changed;

    arena_proposal_t    proposal;

    bool    idarena;

    int         sidepick;

    int         maxteams;

    int         round;
    team_t      *pickupteam[2];

    void        *statsptr;
} arena_t;

extern  int         votetries_setting;
extern  bool    allow_grapple;
extern  bool    broken;

extern  arena_t     arenas[MAX_ARENAS];
extern  int         num_arenas;
extern  bool    idmap;

extern  qmenu_t     *teams;

extern  cvar_t      *admincode;

extern  char        *teamskins[MAX_ARENA_SKINS];
extern  char        *vwepmodels[4];
extern  int    teamskins_precachem[MAX_ARENA_SKINS];
extern  int    teamskins_precachef[MAX_ARENA_SKINS];
extern  int    teamskins_precachecw[MAX_ARENA_SKINS];
extern  int    teamskins_precachecb[MAX_ARENA_SKINS];

extern  char        *omode_descriptions[4];

extern const char   dm_statusbar[];

extern  int         weapon_vals[9];

int         count_players_queue(qmenu_t *head);
void        send_configstring(edict_t *e, int index, char *string);
void        track_SetStats(edict_t *ent);

void        add_to_queue(qmenu_t *node, qmenu_t *head);
qmenu_t     *remove_from_queue(qmenu_t *node, qmenu_t *head);
int         count_queue(qmenu_t *head);

team_t      *add_to_team(edict_t *ent, char *teamname);
void        remove_from_team(edict_t *ent);

void        move_to_arena(edict_t *ent, int arenanum, int mode);
void        SetObserverMode(edict_t *ent);
void        ChangeOMode(edict_t *ent);
void        setteamskin(edict_t *ent, char *userinfo, int skinnum);

void        SendTeamToArena(qmenu_t *team, int arenanum, bool observer, bool announce);
int         AddtoArena(edict_t *ent, int arenanum, int allow_partial, int skip_checks);
void        check_teams(int arenanum);

void        start_voting(edict_t *proposer, int arenanum);
void        multi_arena_think(void);
void        arena_init(edict_t *wsent);

void        reinit_player(edict_t *ent);
void        init_player(edict_t *ent);

void        send_sound_to_arena(char *soundname, int context);

void        eyecam_think(edict_t *ent, usercmd_t *ucmd);
void        track_think(edict_t *ent, usercmd_t *ucmd);
void        track_next(edict_t *ent);
void        track_prev(edict_t *ent);

void        stuffcmd(edict_t *ent, char *s);
void        show_string(int priority, char *s, int context);
bool    checkvwepmodel(char *s);

void        CTFSetIDView(edict_t *ent);
void        CTFPlayerResetGrapple(edict_t *ent);
void        CTFResetGrapple(edict_t *self);
void        CTFGrapplePull(edict_t *self);
void        CTFGrappleFire(edict_t *ent, const vec3_t g_offset, int damage, int effect);
void        CTFWeapon_Grapple(edict_t *ent);

char        *getarenaname(int arenanum);
void        menu_centerprint(edict_t *ent, char *message);

extern  motd_t      motd;
void        motd_menu(edict_t *ent);

void        GSLogStartup(void);
void        GSLogShutdown(void);
void        GSLogNewmap(void);
void        GSLogEnter(edict_t *ent);
void        GSLogExit(edict_t *ent);
void        GSLogDeath(edict_t *self, edict_t *inflictor, edict_t *attacker);

int         InitStatsConnection(int port);
int         IsStatsConnected(void);
void        CloseStatsConnection(void);
char        *GetChallenge(void *game);
char        *GenerateAuth(char *cdkey, char *challenge, char *outbuf);
void        *NewGame(int mode);
void        FreeGame(void *game);
int         SendGameSnapShot(void *game, char *gamedata, int done);
void        NewPlayer(void *gamep, int index, char *name);
void        RemovePlayer(void *gamep, int index);
void        NewTeam(void *gamep, int index, char *name);
void        RemoveTeam(void *gamep, int teamnum);
int         GetPlayerIndex(void *gamep, int index);
int         GetTeamIndex(void *gamep, int index);

void        NewStatsPlayer(void *gamep, edict_t *ent, int team);
void        ValidatePlayer(edict_t *ent, void *gamep);
void        set_server_bucket_info(int arenanum);
#ifdef _WIN32
int         NetShutdown(int mode);
#endif

extern char gcd_gamename[256];
extern char gcd_secret_key[256];

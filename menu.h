#ifndef _MENU_H
#define _MENU_H

typedef struct qmenu_s {
    void            *it;
    struct qmenu_s  *next;
    struct qmenu_s  *prev;
} qmenu_t;

typedef int (*menuselect_t)(edict_t *ent, qmenu_t *menu, qmenu_t *item, int arg);

typedef struct {
    char            *text;
    char            *value;
    int             num;
    menuselect_t    select;
} menuitem_t;

#define MAXSTATUSBAR    1400
#define MAXMENUTEXT     MAXSTATUSBAR

char        *LoPrint(char *string);
char        *HiPrint(char *string);
bool    MenuThink(edict_t *ent);
void        MenuNext(edict_t *ent);
void        MenuPrev(edict_t *ent);
void        UseMenu(edict_t *ent, int arg);
qmenu_t     *CreateQMenu(edict_t *ent, char *title);
qmenu_t     *AddMenuItem(qmenu_t *menu, char *text, char *value, int num, menuselect_t select);
void        FinishMenu(edict_t *ent, qmenu_t *menu, bool show);
void        DisplayMenu(edict_t *ent);
void        DisplaySimpMenu(edict_t *ent);
void        PrintMenuQueue(edict_t *ent);
void        SendStatusBar(edict_t *ent, const char *string, bool transmit);
void        clear_menus(edict_t *ent);

#endif // _MENU_H

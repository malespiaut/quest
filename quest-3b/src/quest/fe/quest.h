#ifndef FE__QUEST_H
#define FE__QUEST_H


void InitQuestCore(void);
/* from quest.c, should be called before and after main loop */
void InitQuest(int pargc, char **pargv);
void DoneQuest(void);


#endif


#ifndef GROUP_H
#define GROUP_H


group_t *G_New(void);
void G_Free(group_t *g);
void G_FreeC(group_t *g);

void G_Link(group_t *g);
void G_Unlink(group_t *g);
group_t *G_Duplicate(group_t *dest,group_t *src);

int G_Size(group_t *g);

void G_Update(group_t *g);

map_uid_t CreateGroup(const char *groupname);
void RemoveGroup(const char *groupname);
map_uid_t FindVisGroup(map_uid_t first);

#endif


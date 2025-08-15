
#ifndef LIST_H
#define LIST_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct list
{
	unsigned int objdata_len;		
	void *objdata;
	struct list *next;
}List;


//extern bool MoveUp(List **head, void *pobjdata, unsigned int obj_size);
//extern bool MoveDown(List **head, void *pobjdata, unsigned int obj_size);
//extern bool iMoveUp(List **head, unsigned int index);
//extern bool iMoveDown(List **head, unsigned int index);	
extern bool Add(List **head,void *objdata,unsigned int obj_size);
extern bool Delete(List **head,void *objdata, unsigned int obj_size);
extern void *iDelete(List **head, unsigned int index);
extern bool DeleteFirst(List **head);

//extern void Display(List *head, unsigned int type);
extern bool Insert(List **head,void *pobjdata,unsigned int index,unsigned int obj_size);
extern unsigned int Search(List *head,void *pobjdata,unsigned int obj_size);
extern void Sort(List **);
extern void FreeList(List *head);
extern unsigned int Get_ListLen(List *head);
extern void *iPeek(List *head, unsigned int index);

#endif



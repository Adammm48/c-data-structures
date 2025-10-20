#include "sort.h"
#include <stddef.h>
#include <stdlib.h>

void insertion_sort(LinkedList *list, int (*compare)(void *, void *))
{
Node *current, *key, *move, *next;

if (!list || !list->head || !list->head->next)
return;

current = list->head->next;

while (current) {
key = current;
move = current->prev;
next = current->next;

if (key->prev)
key->prev->next = key->next;
if (key->next)
key->next->prev = key->prev;

if (list->head == key)
list->head = key->next;
if (list->tail == key)
list->tail = key->prev;

while (move && compare(move->data, key->data) > 0)
move = move->prev;

if (!move) {
key->prev = NULL;
key->next = list->head;
list->head->prev = key;
list->head = key;
} else {
key->prev = move;
key->next = move->next;
move->next->prev = key;
move->next = key;
}

if (!key->next)
list->tail = key;

current = next;
}
}

/* ===== TASK 2: MERGE SORT BELOW ===== */

static Node *split_list(Node *head)
{
Node *slow = head;
Node *fast = head;
Node *mid = NULL;

while (fast && fast->next) {
fast = fast->next->next;
mid = slow;
slow = slow->next;
}

if (mid)
mid->next = NULL;
if (slow)
slow->prev = NULL;

return slow;
}

static Node *merge_lists(Node *a, Node *b, int (*compare)(void *, void *))
{
Node *head = NULL;
Node *tail = NULL;

while (a && b) {
Node *chosen;

if (compare(a->data, b->data) <= 0) {
chosen = a;
a = a->next;
} else {
chosen = b;
b = b->next;
}

chosen->prev = chosen->next = NULL;

if (!head) {
head = tail = chosen;
} else {
tail->next = chosen;
chosen->prev = tail;
tail = chosen;
}
}

while (a) {
Node *next = a->next;
a->prev = a->next = NULL;

if (!head) {
head = tail = a;
} else {
tail->next = a;
a->prev = tail;
tail = a;
}

a = next;
}

while (b) {
Node *next = b->next;
b->prev = b->next = NULL;

if (!head) {
head = tail = b;
} else {
tail->next = b;
b->prev = tail;
tail = b;
}

b = next;
}

return head;
}

static Node *merge_sort_recursive(Node *head, int (*compare)(void *, void *))
{
Node *mid;

if (!head || !head->next)
return head;

mid = split_list(head);
head = merge_sort_recursive(head, compare);
mid = merge_sort_recursive(mid, compare);

return merge_lists(head, mid, compare);
}

void merge_sort(LinkedList *list, int (*compare)(void *, void *))
{
Node *new_head;
Node *temp;

if (!list || !list->head || !list->head->next)
return;

new_head = merge_sort_recursive(list->head, compare);
list->head = new_head;

temp = new_head;
while (temp->next)
temp = temp->next;

list->tail = temp;
}

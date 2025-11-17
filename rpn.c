#include "rpn.h"
#include "stack.h"
#include "queue.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int is_operator(char c)
{
return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
}

static int precedence(char c)
{
if (c == '+' || c == '-') return 1;
if (c == '*' || c == '/') return 2;
if (c == '^') return 3;
return -1;
}

static int is_left_associative(char c)
{
return (c != '^');
}

static char *make_token(const char *start, int len)
{
char *t = (char *) malloc(len + 1);
int i;
if (!t) return NULL;
for (i = 0; i < len; i++)
t[i] = start[i];
t[len] = '\0';
return t;
}

/* =============== TASK 3 =============== */

Queue *infix_to_postfix(char *expr)
{
Stack *opstack = initialise_stack();
Queue *output = initialise_queue();

int i = 0;
int start = 0;

char op;
char *num = NULL;
char *top = NULL;
char topc = 0;
char *opstr = NULL;
char *p = NULL;
int found = 0;
char *token = NULL;

char prev = 0;
int j;

if (!expr || !*expr) {
free_stack(opstack);
free_queue(output);
return NULL;
}

while (expr[i]) {

if (isspace((unsigned char) expr[i])) {
i++;
continue;
}

prev = 0;
for (j = i - 1; j >= 0; j--) {
if (!isspace((unsigned char) expr[j])) {
prev = expr[j];
break;
}
}

if (isdigit((unsigned char) expr[i]) ||
((expr[i] == '+' || expr[i] == '-') &&
(isdigit((unsigned char) expr[i+1]) || expr[i+1] == '.') &&
(i == 0 ||
prev == '(' ||
is_operator(prev)))) {

start = i;
i++;

while (isdigit((unsigned char) expr[i]) || expr[i] == '.')
i++;

num = make_token(expr + start, i - start);
if (!num) {
free_stack(opstack);
free_queue(output);
return NULL;
}

push_queue(output, num, strlen(num) + 1);
free(num);
continue;
}

if (is_operator(expr[i])) {
op = expr[i];

while (opstack->tail) {
top = (char *) peek_stack(opstack);
if (!top) break;

topc = top[0];

if (is_operator(topc) &&
((is_left_associative(op) &&
precedence(op) <= precedence(topc)) ||
(!is_left_associative(op) &&
precedence(op) < precedence(topc)))) {

p = (char *) pop_stack(opstack);
push_queue(output, p, strlen(p) + 1);
free(p);
} else {
break;
}
}

opstr = make_token(&op, 1);
if (!opstr) {
free_stack(opstack);
free_queue(output);
return NULL;
}

push_stack(opstack, opstr, 2);
free(opstr);
i++;
continue;
}

if (expr[i] == '(') {
token = make_token("(", 1);
if (!token) {
free_stack(opstack);
free_queue(output);
return NULL;
}
push_stack(opstack, token, 2);
free(token);
i++;
continue;
}

if (expr[i] == ')') {
found = 0;

while (opstack->tail) {
p = (char *) pop_stack(opstack);

if (p[0] == '(') {
free(p);
found = 1;
break;
}

push_queue(output, p, strlen(p) + 1);
free(p);
}

if (!found) {
free_stack(opstack);
free_queue(output);
return NULL;
}

i++;
continue;
}

free_stack(opstack);
free_queue(output);
return NULL;
}

while (opstack->tail) {
p = (char *) pop_stack(opstack);

if (p[0] == '(' || p[0] == ')') {
free(p);
free_stack(opstack);
free_queue(output);
return NULL;
}

push_queue(output, p, strlen(p) + 1);
free(p);
}

free_stack(opstack);
return output;
}

/* =============== TASK 4 =============== */

double evaluate_rpn(Queue *queue)
{
Stack *stack;
void *item;
char *tok;
char *endptr;
double value;
double a, b, result;
void *pa;
void *pb;
void *resptr;

if (!queue)
return HUGE_VAL;

stack = initialise_stack();

while ((item = pop_queue(queue))) {
tok = (char *) item;

if (is_operator(tok[0]) && tok[1] == '\0') {

pb = pop_stack(stack);
pa = pop_stack(stack);

if (!pa || !pb) {
free(item);
if (pa) free(pa);
if (pb) free(pb);
free_stack(stack);
return HUGE_VAL;
}

memcpy(&b, pb, sizeof(double));
memcpy(&a, pa, sizeof(double));
free(pa);
free(pb);

if (tok[0] == '+') result = a + b;
else if (tok[0] == '-') result = a - b;
else if (tok[0] == '*') result = a * b;
else if (tok[0] == '/') {
if (b == 0.0) {
free(item);
free_stack(stack);
return HUGE_VAL;
}
result = a / b;
}
else if (tok[0] == '^') result = pow(a, b);
else {
free(item);
free_stack(stack);
return HUGE_VAL;
}

push_stack(stack, &result, sizeof(double));
free(item);
}
else {
endptr = NULL;
value = strtod(tok, &endptr);

if (!endptr || *endptr != '\0') {
free(item);
free_stack(stack);
return HUGE_VAL;
}

push_stack(stack, &value, sizeof(double));
free(item);
}
}

resptr = pop_stack(stack);

if (!resptr || stack->tail) {
if (resptr) free(resptr);
free_stack(stack);
return HUGE_VAL;
}

memcpy(&result, resptr, sizeof(double));
free(resptr);
free_stack(stack);

return result;
}

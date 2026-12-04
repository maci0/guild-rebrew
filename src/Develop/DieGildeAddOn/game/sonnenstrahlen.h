#ifndef SONNENSTRAHLEN_H
#define SONNENSTRAHLEN_H

/* Inferred interface; native constructors return their scene object. */
char* CreateSonnenstrahlen(void);
void StartSonnenstrahlen(char* objekt);
void StopSonnenstrahlen(char* objekt, int phase);

#endif

#ifndef SONNENSTRAHLEN_H
#define SONNENSTRAHLEN_H

/* Inferred interface; native constructors return their scene object. */
char* d3t_CreateSun(void);
void StartSonnenstrahlen(char* objekt);
void d3t_FadeOutSun(char* objekt, int phase);

#endif

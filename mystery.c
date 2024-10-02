#include <ctype.h>
#include <stdio.h>
#include <string.h>

void mystery(char *s) {
  char *t, *u;// on declare deux pointeur u et t
  t = u = s; // t et u pointe vers s
  while(isspace(*t) && *t!='\0')
 t++;// on deplace le curseur

memmove(s,t,strlen(t)+1);
  // printf ("Valeur 1 t :%s\n",t);
 
  t = s+strlen(s)-1;
  while   (t>s&&isspace(*t))
 t--;
  *(t+1)='\0';  
}


int main(void) {
  // Declare un tableau de char de taille 4096
    char b[4096];
  while (fgets(b,sizeof(b),stdin))
  {
    mystery(b);
    puts(b);
  }
  return 0;
}



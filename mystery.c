#include <ctype.h>
#include <stdio.h>
#include <string.h>

void mystery(char *s) {
  char *t, *u;
  t = u = s;
  while(isspace(*t) && *t!='\0') t++;
  while (*(t-1)!='\0') {*u = *t;
      t++; u++;}
  t = s+strlen(s)-1;
  while   (t>s&&isspace(*t)) t--;
  *(t+1)='\0';  
}




int main(void) {
  char b[4096];
  while (fgets(b,sizeof(b),stdin))
  {
    mystery(b);
    puts(b);
  }
  return 0;
}






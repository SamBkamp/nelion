#include <stdio.h>
#include <stdlib.h>
#include <time.h>


typedef struct{
  time_t date;
  double close;
  long volume;
  double open;
  double high;
  double low;
}day;

#include "data.h"

/*
  TODO:
  momentum = Pt/Pt-n
  TCI = Dn/Dm  * 100
  TO = Pt/Dn * 100
  OBOS = ((Hn - Pt)/(Hn-Ln)) * 100

 */

int main(int argc, char* argv[]){
  int t = 10;
  double price_n = data[0].close;
  double price_t = data[t].close;
  printf("momentum for t = %d: %.2f%%\n", t, (price_n / price_t)*100);

}

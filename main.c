#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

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
  int t = 5;
  assert(t < data_len);

  for(int i = data_len - t; i >= 0; i--){
    double price_n = data[i+1].close;
    double price_t = data[i+t-1].close;
    double momentum = (price_n / price_t)*100;
    printf("momentum for t = %d: %.2f%%\n", t, momentum);
  }



}

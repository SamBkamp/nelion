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
  TCI = Dn/Dm  * 100
  TO = Pt/Dn * 100
  OBOS = ((Hn - Pt)/(Hn-Ln)) * 100

 */

void print_moment(day *data, int t);
void print_tci(day *day, unsigned int data_len, unsigned int n);
double sma(day *data, unsigned int data_len, const unsigned int start, unsigned int n);

int main(int argc, char* argv[]){
  int t = 5;
  assert(t < data_len);
  print_moment(data, t);

  print_tci(data, data_len, 5);

}

void print_moment(day *data, int t){
  printf("date,price,momentum\n");
  for(int i = 0; i < data_len - t; i++){
    double price_n = data[i].close;
    double price_t = data[i+t].close;
    double momentum = (price_n / price_t)*100;
    printf("%d,%.2f,%.2f\n", data[i].date, data[i].close, momentum);
  }
}

void print_tci(day *day, unsigned int data_len, unsigned int n){
  printf("%d-day moving average: %.2f\n", n, sma(data, data_len, 0, n));

}


double sma(day *data, unsigned int data_len, const unsigned int start, unsigned int n){
  double sm_average = 0;
  for(int i = start; i < start+n; i++){
    sm_average+=data[i].close;
  }
  return sm_average/n;
}

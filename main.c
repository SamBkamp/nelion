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
  OBOS = ((Hn - Pt)/(Hn-Ln)) * 100

 */

double moment(day *data, int t, int i);
double tci(day *day, unsigned int data_len, int i, unsigned int n, unsigned int m);
double to(day *data, unsigned int data_len, int i, unsigned int);
double obos(day *data, unsigned int i, unsigned int n);
double sma(day *data, unsigned int data_len, const unsigned int start, unsigned int n);

int main(int argc, char* argv[]){
  int t = 5;
  unsigned int n = 5;
  unsigned int m = 10;
  assert(t < data_len);
  assert(n<m);
  double last_momentum = 0;


  printf("date,price,momentum,tci,to\n");
  for(int i = data_len-t; i >= 0 ; i--){
    double momentum = moment(data, t, i);
    double tci_val = tci(data, data_len, i, n, m);
    double trend_osc = to(data, data_len, i, n);
    printf("%d,%.2f,%.2f,%.2f,%.2f,",
           data[i].date, data[i].close,
           momentum,
           tci_val,
           trend_osc);
    if(last_momentum < 100 && momentum > 100 && last_momentum != 0)
      printf(" momentum crossed 100 upwards!");
    if(last_momentum > 100 && momentum < 100)
      printf(" momentum crossed 100 downwards!");

    if(tci_val > 100)
      printf(" trend confirmed");
    else
      printf(" trend unconfirmed");
    printf("\n");
    last_momentum = momentum;
  }
}

double moment(day *data, int t, int i){
  double price_n = data[i].close;
  double price_t = data[i+t].close;
  double momentum = (price_n / price_t)*100;
  return momentum;

}

double tci(day *day, unsigned int data_len, int i, unsigned int n, unsigned int m){
  double dn = sma(data, data_len, i, n);
  double dm = sma(data, data_len, i, m);
  return (dn/dm)*100;
}



//  TO = Pt/Dn * 100
double to(day *data, unsigned int data_len, int i, unsigned int n){
  return (data[i].close/sma(data, data_len, i, n))*100;
}


// OBOS = ((Hn - Pt)/(Hn-Ln)) * 100
double obos(day *data, unsigned int i, unsigned int n){
  double top = data[n].high - data[i].close;
  double bottom = data[n].high/data[n].low;
  return (top/bottom)*100;
}

double sma(day *data, unsigned int data_len, const unsigned int start, unsigned int n){
  double sm_average = 0;
  for(int i = start; i < start+n; i++){
    sm_average+=data[i].close;
  }
  return sm_average/n;
}

#!/usr/bin/env python3

from datetime import datetime

i = 0
with open("C_historical_data.csv", "r") as file:
    print("day data[] = {")
    for line in file:
        if(i == 0):
            i+=1
            continue
        arr = line[:-1].split(",")
        print("{")
        for i in range(0, len(arr)):
            if(i == 0):
                dt = datetime.strptime(arr[i], "%m/%d/%Y")
                print("\t" + str(int(dt.timestamp())) + ", ")
                continue
            elif(i != 2):            
                print("\t" + arr[i][1:] + ", ")
                continue
            print("\t" + arr[i] + ", ")
        print("},")
    print("}")

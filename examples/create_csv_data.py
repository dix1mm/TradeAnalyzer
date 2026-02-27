import sys
import random

count = 100
min_price = 10
max_price = 1000
time_increment = 10

if len(sys.argv) > 1:
    count = int(sys.argv[1])
if len(sys.argv) > 2:
    min_price = int(sys.argv[2])
if len(sys.argv) > 3:
    max_price = int(sys.argv[3])

curr_time = 0
is_bid = True

with open('data.csv', 'w', encoding='utf-8') as file:
    file.write("receive_ts;exchange_ts;price;quantity;side\n")
    for i in range(count):
        curr_time += time_increment
        is_bid = not is_bid
        receive_ts = curr_time
        exchange_ts = random.randint(10, 13)
        price = random.randint(min_price, max_price)
        quantity = random.randint(1, 3)
        side =  ("bid", "ask")[is_bid]
        file.write(f"{receive_ts};{exchange_ts};{price};{quantity};{side}\n")

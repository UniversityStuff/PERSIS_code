import datetime
import random
import numpy as np
import time
import fastcrc

def create_test_message(msg_id, status):

    mytime = int(time.time() * 1000)

    random_value_1 = random.randint(20,60)
    random_value_2 = random.randint(20,60)
    random_value_3 = random.randint(20,60)
    random_value_4 = random.randint(20,60)
    random_value_5 = random.randint(20,60)

    message = [0] * 24
    message[0] = msg_id
    message[1] = status
    message[2] = 1
    message[3] = (random_value_1 >> 8) & 0xFF
    message[4] = random_value_1 & 0xFF
    message[5] = 2
    message[6] = (random_value_2 >> 8) & 0xFF
    message[7] = random_value_2 & 0xFF
    message[8] = 3
    message[9] = (random_value_3 >> 8) & 0xFF
    message[10] = random_value_3 & 0xFF
    message[11] = 4
    message[12] = (random_value_4 >> 8) & 0xFF
    message[13] = random_value_4 & 0xFF
    message[14] = 5
    message[15] = (random_value_5 >> 8) & 0xFF
    message[16] = random_value_5 & 0xFF
    message[17] = 0x00
    message[18] = 0x00
    message[19] = (mytime >> 16) & 0xFF
    message[20] = (mytime >> 8) & 0xFF
    message[21] = mytime & 0xFF
    message[22] = 0x00
    message[23] = 0x00

    myCRC = fastcrc.crc16.mcrf4xx(bytes(message))
    message[22] = (myCRC >> 8) & 0xFF
    message[23] = myCRC & 0xFF

    # # Corrupt the message with a probability of 10%
    # if random.randint(1, 10) == 1:
    #     message[23] = 0x00

    random_value_1 = random.randint(20,60)
    random_value_2 = random.randint(20,60)
    random_value_3 = random.randint(20,60)
    random_value_4 = random.randint(20,60)
    random_value_5 = random.randint(20,60)

    msg_id = msg_id + 1
    message1 = [0] * 24
    message1[0] = msg_id
    message1[1] = status
    message1[2] = 6
    message1[3] = (random_value_1 >> 8) & 0xFF
    message1[4] = random_value_1 & 0xFF
    message1[5] = 7
    message1[6] = (random_value_2 >> 8) & 0xFF
    message1[7] = random_value_2 & 0xFF
    message1[8] = 8
    message1[9] = (random_value_3 >> 8) & 0xFF
    message1[10] = random_value_3 & 0xFF
    message1[11] = 9
    message1[12] = (random_value_4 >> 8) & 0xFF
    message1[13] = random_value_4 & 0xFF
    message1[14] = 10
    message1[15] = (random_value_5 >> 8) & 0xFF
    message1[16] = random_value_5 & 0xFF
    message1[17] = 0x00
    message1[18] = 0x00
    message1[19] = (mytime >> 16) & 0xFF
    message1[20] = (mytime >> 8) & 0xFF
    message1[21] = mytime & 0xFF
    message1[22] = 0x00
    message1[23] = 0x00

    myCRC = fastcrc.crc16.mcrf4xx(bytes(message1))
    message1[22] = (myCRC >> 8) & 0xFF
    message1[23] = myCRC & 0xFF

    # # Corrupt the message with a probability of 10%
    # if random.randint(1, 10) == 1:
    #     message1[23] = 0x00


    random_value_1 = random.randint(20,60)
    random_value_2 = random.randint(20,60)
    random_value_3 = random.randint(20,60)
    random_value_4 = random.randint(20,60)
    random_value_5 = random.randint(20,60)

    msg_id = msg_id + 1
    message2 = [0] * 24
    message2[0] = msg_id
    message2[1] = status
    message2[2] = 11
    message2[3] = (random_value_1 >> 8) & 0xFF
    message2[4] = random_value_1 & 0xFF
    message2[5] = 12
    message2[6] = (random_value_2 >> 8) & 0xFF
    message2[7] = random_value_2 & 0xFF
    message2[8] = 0x00
    message2[9] = 0x00
    message2[10] = 0x00
    message2[11] = 0x00
    message2[12] = 0x00
    message2[13] = 0x00
    message2[14] = 0x00
    message2[15] = 0x00
    message2[16] = 0x00
    message2[17] = 0x00
    message2[18] = 0x00
    message2[19] = (mytime >> 16) & 0xFF
    message2[20] = (mytime >> 8) & 0xFF
    message2[21] = mytime & 0xFF
    message2[22] = 0x00
    message2[23] = 0x00

    myCRC = fastcrc.crc16.mcrf4xx(bytes(message2))
    message2[22] = (myCRC >> 8) & 0xFF
    message2[23] = myCRC & 0xFF

    # # Corrupt the message with a probability of 10%
    # if random.randint(1, 10) == 1:
    #     message2[23] = 0x00

    return message, message1, message2


    # // ### Data for downlink
    # // The data id matches the following table:
    # // | Data id | Description |
    # // |---------|--------------------------------------|
    # // | 1 | Distance between nozzle and printing bed |
    # // | 2 | Temperature of extrudate 1 |
    # // | 3 | Temperature of extrudate 2 |
    # // | 4 | Temperature of UV-LEDs 1 |
    # // | 5 | Temperature of UV-LEDs 2 |
    # // | 6 | Temperature of resin cartriges 1 |
    # // | 7 | Temperature of resin cartriges 2 |
    # // | 8 | Ambient pressure |
    # // | 9 | Ambient temperature |
    # // | 10 | Ambient acceleration X |
    # // | 11 | Ambient acceleration Y |
    # // | 12 | Ambient acceleration Z |
    # // | 100 | New Iteration |
# RXSM_connector.py
import threading
import fastcrc
import serial
import time
import struct
from api_rocket.db import Database
from create_test_data import create_test_message

# Create an instance of the Database class
db = Database()
db_lock = threading.Lock()

def setup():
    # Open the serial connection
    ser = serial.Serial('COM4', baudrate=38400, bytesize=8, stopbits=1, parity='N')
    ser.flush()
    ser.reset_input_buffer()
    print(ser.name)
    return ser

def reader(ser):
    incoming_message = None
    if ser.in_waiting > 23:
        # print("Data received")
        incoming_message = ser.read(size=24)
    return incoming_message

def writer(ser, message):
    if message:
        print("Sending data")
        ser.write(message)

def handle_incoming_message(message):
    state = __decode_v2(message)
    with db_lock:
        db.write_multiple_to_db("IncomingMessageStatus", "IncomingMessageCorruption", False, "State", state, time.time())

def __decode_v2(message):

    with db_lock:
        current_iteration = db.get_iteration()
    status = message[1]
    time_stamp = int.from_bytes(message[19:22], byteorder='big')
    print("Status: ", status)
    data = {}
    i = 2
    pixel_steam = False

    # Smaller than 18 because the message is 24 bytes long and the last 6 bytes are not data
    while i < 18:
        item_id = message[i]
        # Break if the item_id is 0 as per the protocol
        if item_id == 0:
            break

        if 19 <= item_id <= 98:
            pixel_steam = True

        value = struct.unpack('>h', message[(i + 1): (i + 3)])[0]
        data[__get_name_by_id(item_id)] = value
        i += 3

    if pixel_steam:
        with db_lock:
            db.create_or_update_with_same_timestamp_pixel_stram(data, time_stamp, current_iteration, temp_data=False)
        return status

    if "NewIteration" in data:
        with db_lock:
            db.add_iteration()
        print("New Iteration: ", current_iteration)
        return status

    if "ConfirmationOfMessage" in data:
        with db_lock:
            db.update_status_of_data_for_uplink_message_id(data["ConfirmationOfMessage"], "confirmed")
        print("Confirmation of message")
        return status

    # Save the data to the "SensorData" table
    if "TemperatureOfExtrudate1" in data or "TemperatureOfResinCartriges1" in data:
        with db_lock:
            db.create_or_update_with_same_timestamp(data, time_stamp, current_iteration, temp_data=True)
        return status

    with db_lock:
        db.create_or_update_with_same_timestamp(data, time_stamp, current_iteration, temp_data=False)
    return status

def __get_name_by_id(item_number):
    switcher = {
        1: "DistanceBetweenNozzleAndPrintingBed",
        2: "TemperatureOfExtrudate1",
        3: "TemperatureOfExtrudate2",
        4: "TemperatureOfUVLEDs1",
        5: "TemperatureOfUVLEDs2",
        6: "TemperatureOfResinCartriges1",
        7: "TemperatureOfResinCartriges2",
        8: "AmbientPressure",
        10: "AmbientAccelerationX",
        11: "AmbientAccelerationY",
        12: "AmbientAccelerationZ",
        13: "IRCamGoodImage",
        19: "UVColumnValue1",
        20: "UVColumnValue2",
        21: "UVColumnValue3",
        22: "UVColumnValue4",
        23: "UVColumnValue5",
        24: "UVColumnValue6",
        25: "UVColumnValue7",
        26: "UVColumnValue8",
        27: "UVColumnValue9",
        28: "UVColumnValue10",
        29: "UVColumnValue11",
        30: "UVColumnValue12",
        31: "UVColumnValue13",
        32: "UVColumnValue14",
        33: "UVColumnValue15",
        34: "UVColumnValue16",
        35: "UVColumnValue17",
        36: "UVColumnValue18",
        37: "UVColumnValue19",
        38: "UVColumnValue20",
        39: "UVColumnValue21",
        40: "UVColumnValue22",
        41: "UVColumnValue23",
        42: "UVColumnValue24",
        43: "UVColumnValue25",
        44: "UVColumnValue26",
        45: "UVColumnValue27",
        46: "UVColumnValue28",
        47: "UVColumnValue29",
        48: "UVColumnValue30",
        49: "UVColumnValue31",
        50: "UVColumnValue32",
        51: "UVColumnValue33",
        52: "UVColumnValue34",
        53: "UVColumnValue35",
        54: "UVColumnValue36",
        55: "UVColumnValue37",
        56: "UVColumnValue38",
        57: "UVColumnValue39",
        58: "UVColumnValue40",
        59: "UVColumnValue41",
        60: "UVColumnValue42",
        61: "UVColumnValue43",
        62: "UVColumnValue44",
        63: "UVColumnValue45",
        64: "UVColumnValue46",
        65: "UVColumnValue47",
        66: "UVColumnValue48",
        67: "UVColumnValue49",
        68: "UVColumnValue50",
        69: "UVColumnValue51",
        70: "UVColumnValue52",
        71: "UVColumnValue53",
        72: "UVColumnValue54",
        73: "UVColumnValue55",
        74: "UVColumnValue56",
        75: "UVColumnValue57",
        76: "UVColumnValue58",
        77: "UVColumnValue59",
        78: "UVColumnValue60",
        79: "UVColumnValue61",
        80: "UVColumnValue62",
        81: "UVColumnValue63",
        82: "UVColumnValue64",
        83: "UVColumnValue65",
        84: "UVColumnValue66",
        85: "UVColumnValue67",
        86: "UVColumnValue68",
        87: "UVColumnValue69",
        88: "UVColumnValue70",
        89: "UVColumnValue71",
        90: "UVColumnValue72",
        91: "UVColumnValue73",
        92: "UVColumnValue74",
        93: "UVColumnValue75",
        94: "UVColumnValue76",
        95: "UVColumnValue77",
        96: "UVColumnValue78",
        97: "UVColumnValue79",
        98: "UVColumnValue80",
        100: "NewIteration",
        101: "ConfirmationOfMessage"
    }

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
# // | 10 | Ambient acceleration X |
# // | 11 | Ambient acceleration Y |
# // | 12 | Ambient acceleration Z |
# // | 13 | IR-Cam good image |
# // | 19 | UV Column Value 1 |
# // | 20 | UV Column Value 2 |
# // | 21 | UV Column Value 3 |
# // | 22 | UV Column Value 4 |
# // | 23 | UV Column Value 5 |
# // | 24 | UV Column Value 6 |
# // | 25 | UV Column Value 7 |
# // | 26 | UV Column Value 8 |
# // | 27 | UV Column Value 9 |
# // | 28 | UV Column Value 10 |
# // | 29 | UV Column Value 11 |
# // | 30 | UV Column Value 12 |
# // | 31 | UV Column Value 13 |
# // | 32 | UV Column Value 14 |
# // | 33 | UV Column Value 15 |
# // | 34 | UV Column Value 16 |
# // | 35 | UV Column Value 17 |
# // | 36 | UV Column Value 18 |
# // | 37 | UV Column Value 19 |
# // | 38 | UV Column Value 20 |
# // | 39 | UV Column Value 21 |
# // | 40 | UV Column Value 22 |
# // | 41 | UV Column Value 23 |
# // | 42 | UV Column Value 24 |
# // | 43 | UV Column Value 25 |
# // | 44 | UV Column Value 26 |
# // | 45 | UV Column Value 27 |
# // | 46 | UV Column Value 28 |
# // | 47 | UV Column Value 29 |
# // | 48 | UV Column Value 30 |
# // | 49 | UV Column Value 31 |
# // | 50 | UV Column Value 32 |
# // | 51 | UV Column Value 33 |
# // | 52 | UV Column Value 34 |
# // | 53 | UV Column Value 35 |
# // | 54 | UV Column Value 36 |
# // | 55 | UV Column Value 37 |
# // | 56 | UV Column Value 38 |
# // | 57 | UV Column Value 39 |
# // | 58 | UV Column Value 40 |
# // | 59 | UV Column Value 41 |
# // | 60 | UV Column Value 42 |
# // | 61 | UV Column Value 43 |
# // | 62 | UV Column Value 44 |
# // | 63 | UV Column Value 45 |
# // | 64 | UV Column Value 46 |
# // | 65 | UV Column Value 47 |
# // | 66 | UV Column Value 48 |
# // | 67 | UV Column Value 49 |
# // | 68 | UV Column Value 50 |
# // | 69 | UV Column Value 51 |
# // | 70 | UV Column Value 52 |
# // | 71 | UV Column Value 53 |
# // | 72 | UV Column Value 54 |
# // | 73 | UV Column Value 55 |
# // | 74 | UV Column Value 56 |
# // | 75 | UV Column Value 57 |
# // | 76 | UV Column Value 58 |
# // | 77 | UV Column Value 59 |
# // | 78 | UV Column Value 60 |
# // | 79 | UV Column Value 61 |
# // | 80 | UV Column Value 62 |
# // | 81 | UV Column Value 63 |
# // | 82 | UV Column Value 64 |
# // | 83 | UV Column Value 65 |
# // | 84 | UV Column Value 66 |
# // | 85 | UV Column Value 67 |
# // | 86 | UV Column Value 68 |
# // | 87 | UV Column Value 69 |
# // | 88 | UV Column Value 70 |
# // | 89 | UV Column Value 71 |
# // | 90 | UV Column Value 72 |
# // | 91 | UV Column Value 73 |
# // | 92 | UV Column Value 74 |
# // | 93 | UV Column Value 75 |
# // | 94 | UV Column Value 76 |
# // | 95 | UV Column Value 77 |
# // | 96 | UV Column Value 78 |
# // | 97 | UV Column Value 79 |
# // | 98 | UV Column Value 80 |
# // | 100 | New Iteration |
    return switcher.get(item_number, "Invalid item number")

def __check_checksum(message):
    # Check the checksum of the message
    data = message[0:22]
    data += b'\x00\x00'
    received_checksum = int.from_bytes(message[22:24], byteorder='big')
    calculated_crc = fastcrc.crc16.mcrf4xx(bytes(data))
    return received_checksum == calculated_crc

def create_message(id, status, data_1, data_2):
    message = bytearray(24)
    mytime = int(time.time() * 1000)

    # This should be a federal crime, but looks quite readable
    message[0] = id
    message[1] = status
    message[2] = data_1
    message[3] = (data_2 >> 8) & 0xFF
    message[4] = data_2 & 0xFF
    message[5] = 0x00
    message[6] = 0x00
    message[7] = 0x00
    message[8] = 0x00
    message[9] = 0x00
    message[10] = 0x00
    message[11] = 0x00
    message[12] = 0x00
    message[13] = 0x00
    message[14] = 0x00
    message[15] = 0x00
    message[16] = 0x00
    message[17] = 0x00
    message[18] = 0x00
    message[19] = (mytime >> 16) & 0xFF
    message[20] = (mytime >> 8) & 0xFF
    message[21] = mytime & 0xFF
    message[22] = 0x00
    message[23] = 0x00

    # Calculate checksum
    myCRC = fastcrc.crc16.mcrf4xx(bytes(message))
    message[22] = (myCRC >> 8) & 0xFF
    message[23] = myCRC & 0xFF

    return message

if __name__ == '__main__':
    msg_id = 1

    # Checks how many corrupted messages have been received in a row
    # If the number is too high, the system will be reset
    corruption_counter = 0
    ser = setup()

    while True:

        ### Read incoming message from serial port ###
        incoming_message = reader(ser)
        if incoming_message:
            if __check_checksum(incoming_message):
                thread = threading.Thread(target=handle_incoming_message, args=(incoming_message,))
                thread.start()
                corruption_counter = 0
            else:
                state = 0
                with db_lock:
                    db.write_multiple_to_db("IncomingMessageStatus", "IncomingMessageCorruption", True, "State", state, time.time())
                corruption_counter += 1
                if corruption_counter > 10:
                    print("Too many corrupted messages. Resetting system.")
                    ser.flush()
                    ser.reset_input_buffer()

        ### Send message to serial port###
        with db_lock:
            all_data_for_uplink = db.get_all_data_for_uplink()
        while all_data_for_uplink:
            message_data = all_data_for_uplink.pop(0)
            message_to_send = create_message(msg_id, 0, message_data.get("dataId"), int(message_data.get("value")))
            with db_lock:
                db.update_status_of_data_for_uplink(message_data.get("_id"), "executed", msg_id)
            writer(ser, message_to_send)
            print("Message sent: ", message_data)

            if msg_id == 255:
                msg_id = 0
            else:
                msg_id += 1
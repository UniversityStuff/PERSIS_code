import time

import fastcrc
import serial


def teensy_connector_setup():
    # Open the serial connection
    ser = serial.Serial('/dev/ttyS0', baudrate=115200, bytesize=8, stopbits=1, parity='N')

    ser.flush()
    ser.reset_input_buffer()

    print(ser.name)

    return ser


def ground_station_setup():
    # Open the serial connection
    ser = serial.Serial('/dev/ttyGS0', baudrate=115200, bytesize=8, stopbits=1, parity='N')
    ser.flush()
    ser.reset_input_buffer()
    print(ser.name)

    return ser


def teensy_reader(ser):
    incoming_message = None
    if ser.in_waiting > 0:
        print("Teensy Data received")
        incoming_message = ser.read(size=24)
        # __check_checksum(a)
        # __decode(a)

    #__teensy_writer(ser, incoming_message)
    return incoming_message


def ground_station_reader(ser):
    incoming_message = None
    if ser.in_waiting > 0:
        print("Ground Station Data received")
        incoming_message = ser.read(size=24)
        # __check_checksum(a)
        # __decode(a)

    #__ground_station_writer(ser, incoming_message)
    return incoming_message


def writer(ser, message):
    if message:
        print("Sending data")
        ser.write(message)


def __create_test_message(msg_id, status, temp1, temp2, temp3, temp4, temp5):
    mytime = int(time.time() * 1000)

    message = [0] * 24
    message[0] = msg_id
    message[1] = status
    message[2] = 1
    message[3] = (temp1 >> 8) & 0xFF
    message[4] = temp1 & 0xFF
    message[5] = 2
    message[6] = (temp2 >> 8) & 0xFF
    message[7] = temp2 & 0xFF
    message[8] = 3
    message[9] = (temp3 >> 8) & 0xFF
    message[10] = temp3 & 0xFF
    message[11] = 4
    message[12] = (temp4 >> 8) & 0xFF
    message[13] = temp4 & 0xFF
    message[14] = 5
    message[15] = (temp5 >> 8) & 0xFF
    message[16] = temp5 & 0xFF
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

    return message


def __decode(message):
    print("Message: ", message)
    message_id = message[0]
    status = message[1]
    time_stamp = int.from_bytes(message[19:22], byteorder='big')

    data = {}
    complementary_data = {
        "TemperatureOfExtrudate1": "TemperatureOfExtrudate2",
        "TemperatureOfExtrudate2": "TemperatureOfExtrudate1",
        "TemperatureOfUVLEDs1": "TemperatureOfUVLEDs2",
        "TemperatureOfUVLEDs2": "TemperatureOfUVLEDs1",
        "TemperatureOfResinCartriges1": "TemperatureOfResinCartriges2",
        "TemperatureOfResinCartriges2": "TemperatureOfResinCartriges1"
    }

    i = 2

    # Smaller than 18 because the message is 24 bytes long and the last 6 bytes are not data
    while i < 18:
        item_id = message[i]
        # Break if the item_id is 0 as per the protocol
        if item_id == 0:
            break
        value = int.from_bytes(message[(i + 1): (i + 3)], byteorder='big')
        data[__get_name_by_id(item_id)] = value
        i += 3

    print("Message ID: ", message_id)
    print("Status: ", status)
    print("Time Stamp: ", time_stamp)

    print(__check_checksum(message))

    print("Data: ", data)

    # Save the data to the database
    for key in data:
        print(key)
        print(data[key])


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
        9: "AmbientTemperature",
        10: "AmbientAcceleration"
    }
    return switcher.get(item_number, "Invalid item number")


def __check_checksum(message):
    # Check the checksum of the message
    data = message[0:22]
    data += b'\x00\x00'
    print("Data: ", data)
    received_checksum = int.from_bytes(message[22:24], byteorder='big')
    print("Received Checksum: ", received_checksum)
    calculated_crc = fastcrc.crc16.mcrf4xx(data)
    print("Calculated Checksum: ", calculated_crc)
    if received_checksum != calculated_crc:
        return False
    else:
        return True


if __name__ == '__main__':
    ground_station_ser = ground_station_setup()
    teensy_ser = teensy_connector_setup()

    message_id = 1
    while True:
        # message = create_test_message(message_id, 1, 101, 102, 103, 104, 105)

        teensy_message = teensy_reader(teensy_ser)
        if teensy_message:
            __decode(teensy_message)
            writer(teensy_ser, teensy_message)
        # teensy_writer(teensy_ser, message)

        ground_station_message = ground_station_reader(ground_station_ser)
        if ground_station_message:
            __decode(ground_station_message)
            writer(ground_station_ser, ground_station_message)
        # ground_station_writer(ground_station_ser, message)

        # message_id += 1
        time.sleep(.5)



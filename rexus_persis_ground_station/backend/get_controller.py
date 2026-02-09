import time

from flask import jsonify

import db as db

current_iteration = 0


def get_all_data(last_timestamp=None):
    print('AllData API: Last timestamp:', last_timestamp)
    global current_iteration
    local_iteration = db.get_iteration()
    if current_iteration != local_iteration:
        current_iteration = local_iteration
        last_timestamp = None

    collection = db.get_collection('SensorData' + str(current_iteration))
    query = {}

    if last_timestamp:
        query = {'timeStamp': {'$gt': last_timestamp}}

    cursor = collection.find(query).sort('timeStamp', -1).limit(60)

    time = []
    DistanceBetweenNozzleAndPrintingBed = []
    AmbientPressure = []
    AmbientAccelerationX = []
    AmbientAccelerationY = []
    AmbientAccelerationZ = []
    AmbientAccelerationCombined = []

    try:
        # Skip the first item for it might not be completed
        cursor.next()
    except StopIteration:
        print('AllData API: No data found')
        return jsonify({'time': time, 'DistanceBetweenNozzleAndPrintingBed': DistanceBetweenNozzleAndPrintingBed,
                        'AmbientPressure': AmbientPressure,
                        'AmbientAccelerationX': AmbientAccelerationX, 'AmbientAccelerationY': AmbientAccelerationY,
                        'AmbientAccelerationZ': AmbientAccelerationZ})

    for item in cursor:
        time.append(item.get('timeStamp', None))
        DistanceBetweenNozzleAndPrintingBed.append(item.get('DistanceBetweenNozzleAndPrintingBed', None))
        AmbientPressure.append(checkForNoneValuePressure(item.get('AmbientPressure', None)))
        AmbientAccelerationX.append(checkForNoneValue(item.get('AmbientAccelerationX', None)))
        AmbientAccelerationY.append(checkForNoneValue(item.get('AmbientAccelerationY', None)))
        AmbientAccelerationZ.append(checkForNoneValue(item.get('AmbientAccelerationZ', None)))


    time.reverse()
    DistanceBetweenNozzleAndPrintingBed.reverse()
    AmbientPressure.reverse()
    AmbientAccelerationX.reverse()
    AmbientAccelerationY.reverse()
    AmbientAccelerationZ.reverse()

    print('AllData API: Amount of data sent:', len(time))

    return jsonify({'time': time, 'DistanceBetweenNozzleAndPrintingBed': DistanceBetweenNozzleAndPrintingBed,
                    'AmbientPressure': AmbientPressure,
                    'AmbientAccelerationX': AmbientAccelerationX, 'AmbientAccelerationY': AmbientAccelerationY,
                    'AmbientAccelerationZ': AmbientAccelerationZ})


def get_temp_data(last_timestamp=None):
    print('TempData API: Last timestamp:', last_timestamp)
    global current_iteration
    local_iteration = db.get_iteration()
    if current_iteration != local_iteration:
        current_iteration = local_iteration
        last_timestamp = None

    collection = db.get_collection('TempSensorData' + str(current_iteration))
    query = {}

    if last_timestamp:
        query = {'timeStamp': {'$gt': last_timestamp}}

    cursor = collection.find(query).sort('timeStamp', -1).limit(60)

    time = []
    TemperatureOfExtrudate1 = []
    TemperatureOfExtrudate2 = []
    TemperatureOfUVLEDs1 = []
    TemperatureOfUVLEDs2 = []
    TemperatureOfResinCartriges1 = []
    TemperatureOfResinCartriges2 = []
    IrCamWorking = []

    try:
        # Skip the first item for it might not be completed
        cursor.next()
    except StopIteration:
        print('AllData API: No data found')
        return jsonify({'time': time,
                        'TemperatureOfExtrudate1': TemperatureOfExtrudate1,
                        'TemperatureOfExtrudate2': TemperatureOfExtrudate2,
                        'TemperatureOfUVLEDs1': TemperatureOfUVLEDs1, 'TemperatureOfUVLEDs2': TemperatureOfUVLEDs2,
                        'TemperatureOfResinCartriges1': TemperatureOfResinCartriges1,
                        'TemperatureOfResinCartriges2': TemperatureOfResinCartriges2, 'IrCamWorking': IrCamWorking})

    for item in cursor:
        time.append(item.get('timeStamp', None))
        TemperatureOfExtrudate1.append(checkForNoneValue(item.get('TemperatureOfExtrudate1', None)))
        TemperatureOfExtrudate2.append(checkForNoneValue(item.get('TemperatureOfExtrudate2', None)))
        TemperatureOfUVLEDs1.append(checkForNoneValue(item.get('TemperatureOfUVLEDs1', None)))
        TemperatureOfUVLEDs2.append(checkForNoneValue(item.get('TemperatureOfUVLEDs2', None)))
        TemperatureOfResinCartriges1.append(checkForNoneValue(item.get('TemperatureOfResinCartriges1', None)))
        TemperatureOfResinCartriges2.append(checkForNoneValue(item.get('TemperatureOfResinCartriges2', None)))
        IrCamWorking.append(item.get('IRCamGoodImage', 0))



    time.reverse()
    TemperatureOfExtrudate1.reverse()
    TemperatureOfExtrudate2.reverse()
    TemperatureOfUVLEDs1.reverse()
    TemperatureOfUVLEDs2.reverse()
    TemperatureOfResinCartriges1.reverse()
    TemperatureOfResinCartriges2.reverse()
    IrCamWorking.reverse()

    print('AllData API: Amount of data sent:', len(time))

    return jsonify({'time': time,
                    'TemperatureOfExtrudate1': TemperatureOfExtrudate1,
                    'TemperatureOfExtrudate2': TemperatureOfExtrudate2,
                    'TemperatureOfUVLEDs1': TemperatureOfUVLEDs1, 'TemperatureOfUVLEDs2': TemperatureOfUVLEDs2,
                    'TemperatureOfResinCartriges1': TemperatureOfResinCartriges1,
                    'TemperatureOfResinCartriges2': TemperatureOfResinCartriges2, 'IrCamWorking': IrCamWorking})


def get_status():
    current_time = time.time()
    time_distance = current_time - 10

    collection = db.get_collection('IncomingMessageStatus')
    query = {'timeStamp': {'$gt': time_distance}}

    cursor = collection.find(query).sort('timeStamp', -1)

    state = 'No data'
    total_count = 0
    false_count = 0

    for item in cursor:
        if state == 'No data':
            state = item['State']
        total_count += 1
        if not item['IncomingMessageCorruption']:
            false_count += 1

    percentage_not_corrupted = (false_count / total_count) * 100 if total_count > 0 else 0

    percentage_not_corrupted = round(percentage_not_corrupted, 2)

    if state == 'No data':
        state = 0

    return jsonify({'percentage_not_corrupted': percentage_not_corrupted, 'status': state})


def get_uplink_data():
    collection = db.get_collection('UplinkData')
    cursor = collection.find().sort("timeStamp", -1).limit(30)

    data = []

    for item in cursor:
        data.append({
            'dataId': item.get('dataId'),
            'status': item.get('status'),
            'value': item.get('value'),
            'timeStamp': item.get('timeStamp')
        })

    return jsonify(data)

def checkForNoneValue(value):
    if value is None:
        return None
    else:
        return value /100

def checkForNoneValuePressure(value):
    if value is None:
        return None
    else:
        return value /10

def get_IR_image(last_timestamp):
    return jsonify({'image': 'https://www.3dnatives.com/wp-content/uploads/2019/10/3D-printing-technology.jpg'})


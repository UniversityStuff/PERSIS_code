import time

import db
from flask import jsonify

db = db.get_db()

def clear_uplink_data():
    collection = db.get_collection('UplinkData')
    result = collection.delete_many({})
    return jsonify({'deleted_count': result.deleted_count})

def post_to_rocket(description, value):
    id = 0
    value = int(value)
    if description == 'Lights':
        id = 99
    elif description == 'CheckSensors':
        id = 98
    elif description == 'DeleteDataOnTeensy':
        id = 97
    elif description == 'GetInfraredCameraImage':
        id = 96
    elif description == 'ResetI2CSensors':
        id = 95
    elif description == 'Motor1Speed':
        id = 94
    elif description == 'Motor2Speed':
        id = 93
    elif description == 'Motor3Speed':
        id = 92
    elif description == 'Motor4Speed':
        id = 91
    elif description == 'Motor5Speed':
        id = 90
    elif description == 'UVLED':
        id = 89
    elif description == 'OpenValve':
        id = 88
    elif description == 'CloseValve':
        id = 87
    elif description == 'Valve3':
        id = 86
    elif description == 'Valve4':
        id = 85
    elif description == 'SetFlightMode':
        id = 84
    elif description == 'SetTestMode':
        id = 83
    elif description == 'ChangeDigitalCam':
        id = 82
    elif description == 'EnableTof':
        id = 81
    elif description == 'RestartTeensy':
        id = 80
    elif description == 'ResetMotors':
        id = 79

    db['UplinkData'].insert_one({'dataId': id, 'value': value, 'status': 'toBeExecuted', 'timeStamp': time.time()})
    return 'Executed'

### Data for uplink
# | Data id | Description               |
# |---------|---------------------------|
# | 99      | Lights                    |
# | 98      | Check sensors             |
# | 97      | Delete Data on teensy     |
# | 96      | Get infrared camera image |
# | 95      | Reset I2C sensors         |
# | 94      | Motor 1 Speed             |
# | 93      | Motor 2  Speed            |
# | 92      | Motor 3 Speed             |
# | 91      | Motor 4 Speed             |
# | 90      | Motor 5 Speed             |
# | 89      | UV LED                    |
# | 88      | Open Valves               |
# | 87      | Close                     |
# | 86      | Valve 3                   |
# | 85      | Valve 4                   |
# | 84      | Set Flight Mode           |
# | 83      | Set Test Mode             |
# | 82      | Change Digital Cam        |
# | 81      | Enable Tof                |

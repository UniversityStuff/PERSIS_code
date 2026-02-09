# Rocket Connector

## Data types

We receive data from the rocket processor via a serial connection. The data is sent as a string in the following format:
24 bytes

| Byte    | Description              |
|---------|--------------------------|
| 0       | MessageId                |
| 1       | Status of the experiment |
| 3 - 18  | Data                     |
| 19 - 22 | Timestamp in ms          |
| 23 - 24 | Checksum                 |

The data has the following structure:

- id of the data 1 byte
- data 2 bytes

### Data for downlink
The data id matches the following table:

| Data id | Description |
|---------|--------------------------------------|
| 1 | Distance between nozzle and printing bed |
| 2 | Temperature of extrudate 1 |
| 3 | Temperature of extrudate 2 |
| 4 | Temperature of UV-LEDs 1 |
| 5 | Temperature of UV-LEDs 2 |
| 6 | Temperature of resin cartriges 1 |
| 7 | Temperature of resin cartriges 2 |
| 8 | Ambient pressure |
| 9 | Ambient temperature |
| 10 | Ambient acceleration X |
| 11 | Ambient acceleration Y |
| 12 | Ambient acceleration Z |

### Data for uplink

| Data id | Description               |
|---------|---------------------------|
| 99      | Lights                    |
| 98      | Check sensors             |
| 97      | Delete Data on teensy     |
| 96      | Get infrared camera image |
| 95      | Reset I2C sensors         |
| 94      | Motor 1 Speed             |
| 93      | Motor 2  Speed            |
| 92      | Motor 3 Speed             |
| 91      | Motor 4 Speed             |
| 90      | Motor 5 Speed             |
| 89      | Motor 6 Speed             |



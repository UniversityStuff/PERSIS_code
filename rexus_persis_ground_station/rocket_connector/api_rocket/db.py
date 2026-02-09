# db.py
import time
from pymongo import MongoClient

class Database:
    _instance = None

    def __new__(cls):
        if cls._instance is None:
            cls._instance = super(Database, cls).__new__(cls)
            cls._instance.client = MongoClient('localhost', 27017)
            cls._instance.db = cls._instance.client['PERSIS']
        return cls._instance

    def get_collection(self, name):
        return self.db[name]

    def write_single_to_db(self, key, data, timestamp):
        collection = self.get_collection(key)
        collection.insert_one({key: data, 'timeStamp': timestamp, 'currentTime': time.time()})

    def write_multiple_to_db(self, key, name1, data1, name2, data2, timestamp):
        collection = self.get_collection(key)
        collection.insert_one({name1: data1, name2: data2, 'timeStamp': timestamp, 'currentTime': time.time()})

    def get_all_data_for_uplink(self):
        data = []
        collection = self.get_collection('UplinkData')
        for doc in collection.find({'$or': [{'status': 'toBeExecuted'}, {'status': {'$exists': False}}]}):
            data.append(doc)
        return data

    def update_status_of_data_for_uplink(self, id, status, message_id=None):
        collection = self.get_collection('UplinkData')
        if message_id is None:
            collection.update_one({'_id': id},
                                  {'$set': {'status': status, 'timeStamp': time.time()}})
        else:
            collection.update_one({'_id': id},
                                  {'$set': {'status': status, 'message_id': message_id, 'timeStamp': time.time()}})

    def update_status_of_data_for_uplink_message_id(self, message_id, status):
        collection = self.get_collection('UplinkData')
        collection.update_one({'message_id': message_id},
                              {'$set': {'status': status, 'timeStamp': time.time()}})

    def create_or_update_with_same_timestamp(self, data, timestamp, iteration=0, temp_data=False):
        if temp_data:
            collection_name = 'TempSensorData' + str(iteration)
        else:
            collection_name = 'SensorData' + str(iteration)
        collection = self.get_collection(collection_name)
        collection.update_one({'timeStamp': timestamp}, {'$set': data}, upsert=True)


    def create_or_update_with_same_timestamp_pixel_stram(self, data, timestamp, iteration=0, temp_data=False):
        collection_name = 'PixelData' + str(iteration)
        collection = self.get_collection(collection_name)
        collection.update_one({'timeStamp': timestamp}, {'$set': data}, upsert=True)

    def add_iteration(self):
        collection = self.get_collection('Iteration')
        current_iteration = self.get_iteration() + 1
        collection.insert_one({'timeStamp': time.time(), 'iteration': current_iteration})
        return current_iteration

    def get_iteration(self):
        current_iteration = self.get_collection('Iteration').count_documents({})
        return current_iteration - 1
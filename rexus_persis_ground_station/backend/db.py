# Creates the connection to the mongodb database

from pymongo import MongoClient

def get_db():
    client = MongoClient('localhost', 27017)
    db = client['PERSIS']
    return db

def get_iteration():
    db = get_db()
    current_iteration = db['Iteration'].count_documents({})
    return current_iteration - 1

def get_collection(name):
    db = get_db()
    collection = db[name]
    return collection
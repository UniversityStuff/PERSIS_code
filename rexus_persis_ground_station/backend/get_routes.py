from flask import Blueprint, request

from get_controller import *

get_routes = Blueprint('get', __name__)


@get_routes.route('/get_all_data', methods=['GET'])
def get_all_data_route():
    last_timestamp = request.args.get('lastTimestamp')
    return get_all_data(__check_last_timestamp(last_timestamp))

@get_routes.route('/get_temp_data', methods=['GET'])
def get_temp_data_route():
    last_timestamp = request.args.get('lastTimestamp')
    return get_temp_data(__check_last_timestamp(last_timestamp))


@get_routes.route('/get_status', methods=['GET'])
def get_status_route():
    return get_status()


@get_routes.route('/get_uplink_data', methods=['GET'])
def get_uplink_data_route():
    return get_uplink_data()

@get_routes.route('/get_IR_image', methods=['GET'])
def get_IR_image_route():
    last_timestamp = request.args.get('lastTimestamp')
    return get_IR_image(__check_last_timestamp(last_timestamp))


def __check_last_timestamp(last_timestamp):
    if last_timestamp is not None and last_timestamp != 'undefined' and last_timestamp != '[object Object]':
        return int(last_timestamp)
    return None

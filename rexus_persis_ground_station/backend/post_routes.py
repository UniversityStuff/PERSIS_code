from flask import Blueprint, request

from post_controller import *

post_routes = Blueprint('post', __name__)

@post_routes.route('/post-to-rocket', methods=['POST'])
def post_to_rocket_route():
    description = request.args.get('description')
    value = request.args.get('value')
    post_to_rocket(description, value)
    return 'Executed'

@post_routes.route('/clear_uplink_data', methods=['POST'])
def clear_uplink_data_route():
    return clear_uplink_data()
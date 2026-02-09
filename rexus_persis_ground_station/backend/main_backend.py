# Initialisation of the flask app

from flask import Flask, request, jsonify
from get_routes import get_routes
from post_routes import post_routes
from flask_cors import CORS
from adjust_environment_files import adjust_environment_files

app = Flask(__name__)
CORS(app)
app.register_blueprint(get_routes)
app.register_blueprint(post_routes)

# Running the app
if __name__ == '__main__':
    adjust_environment_files()
    app.run(host='0.0.0.0', port=8085, debug=True)

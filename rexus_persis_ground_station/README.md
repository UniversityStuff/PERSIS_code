# PERSIS ground station control software

## Installation

To run the software, you need to have Node.js installed. You can download it from [here](https://nodejs.org/).
As well, you need to have the `npm` package manager installed. It comes with Node.js.

For the backend, you need to have Python 3 installed. You can download it from [here](https://www.python.org/).

### Running the software

To run the software, you need to start the backend and the frontend.
To start the backend, navigate to the `backend` directory and run the following commands:

```bash
pip install -r requirements.txt
python main_backend.py
```

To start the frontend, navigate to the `frontend` directory and run the following commands:

```bash
npm install
npm start
```

To start the rocket_connector, navigate to the `rocket_connector` directory and run the following commands:

```bash
pip install -r requirements.txt
python main_connector.py
```


## Architecture

The software is divided into three main parts: the backend, the frontend, and the rocket connector.

The Backend is just responsible for handling the necessary data for the frontend.
It only performs read operations on the database and sends the data to the frontend.

The rocket connector is responsible for handling the communication with the rocket.

The frontend is responsible for displaying the data to the user and sending the commands to the backend.

Sequence diagram of the architecture:

![alt text](documentation/SequenzDiagram.png "Title")

## License


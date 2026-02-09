import React from 'react';
import './statusIndicator.css';

const StatusIndicator = ({corruption, state}) => {

    const getColor = (value) => {
        const red = Math.min(255, 255 - (value * 2.55));
        const green = Math.min(255, value * 2.55);
        return `rgb(${red}, ${green}, 0)`;
    };

    const getColorBool = (isOn) => {
        return isOn ? 'rgb(0, 255, 0)' : 'rgb(255,0,0)';
    };



    const getStatusFields = (state) => {
        const flight_Mode = state >= 10;
        if (flight_Mode) {
            state -= 10;
        }
        const signal_SODS = state === 1 || state === 2 || state === 3 || state === 7;
        const signal_LO = state === 2 || state === 3 || state === 4 || state === 6;
        const signal_SOE = state === 3 || state === 4 || state === 5 || state === 7;

        return [
            {name: 'SODS', isOn: signal_SODS},
            {name: 'LO', isOn: signal_LO},
            {name: 'SOE', isOn: signal_SOE},
            {name: 'Flight Mode', isOn: flight_Mode}
        ];
    };

    const statusFields = getStatusFields(state);

    return (
        <div className="status-indicator">
            {statusFields.map((field, index) => (
                <div key={index} className="status-field">
                    <span className="status-circle" style={{backgroundColor: getColorBool(field.isOn)}}></span>
                    {field.name}
                </div>
            ))}
            <div className="corruption-indicator" style={{color: getColor(corruption)}}>
                {corruption}% Data Flow
            </div>
        </div>
    );
};

export default StatusIndicator;
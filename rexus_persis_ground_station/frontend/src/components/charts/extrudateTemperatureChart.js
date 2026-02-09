import React from 'react';
import {Line} from 'react-chartjs-2';

const ExtrudateTemperatureChart = ({temperatureData1, temperatureData2, timestamps}) => {
    const data = {
        labels: timestamps,
        datasets: [
            {
                label: 'Zulauf Duese 1',
                data: temperatureData1,
                fill: false,
                backgroundColor: 'rgba(255,99,132,0.4)',
                borderColor: 'rgba(255,99,132,1)',
            },
            {
                label: 'Zulauf Duese 4',
                data: temperatureData2,
                fill: false,
                backgroundColor: 'rgba(54,162,235,0.4)',
                borderColor: 'rgba(54,162,235,1)',
            },
        ],
    };

    const options = {
        animation: false,
        scales: {
            y: {
                display: true,
                title: {
                    display: true,
                    text: 'Temperature (°C)'
                }
            },
            x: {
                display: true,
                title: {
                    display: true,
                    text: 'Time (ms from start)'
                }
            }
        },
    };

    return <Line data={data} options={options}/>;
};

export default ExtrudateTemperatureChart;
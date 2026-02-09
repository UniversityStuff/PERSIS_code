import React from 'react';
import { Line } from 'react-chartjs-2';

const ResinTemperatureChart = ({ temperatureData1, temperatureData2, timestamps }) => {
    const data = {
        labels: timestamps,
        datasets: [
            {
                label: 'Harztank 4',
                data: temperatureData1,
                fill: false,
                backgroundColor: 'rgba(255,206,86,0.4)',
                borderColor: 'rgba(255,206,86,1)',
            },
            {
                label: 'Harztank 1',
                data: temperatureData2,
                fill: false,
                backgroundColor: 'rgba(75,192,192,0.4)',
                borderColor: 'rgba(75,192,192,1)',
            },
        ],
    };

    const options = {
        animation: false,
        scales: {
            x: {
                title: {
                    display: true,
                    text: 'Time (ms)',
                },
            },
            y: {
                title: {
                    display: true,
                    text: 'Temperature (°C)',
                },
            },
        },
    };

    return <Line data={data} options={options} />;
};

export default ResinTemperatureChart;
import React from 'react';
import { Line } from 'react-chartjs-2';

const AmbientTemperatureChart = ({ temperatureData, timestamps }) => {
    const data = {
        labels: timestamps,
        datasets: [
            {
                label: 'Ambient Temperature',
                data: temperatureData,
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

export default AmbientTemperatureChart;